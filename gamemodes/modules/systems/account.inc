/*
    Регистрация, авторизация и сохранение аккаунтов.
    Пароли хранятся как SHA-256 от «пароль + индивидуальная соль».
*/

#if defined _rp_account_included
    #endinput
#endif
#define _rp_account_included

static const Float:LOGIN_CAM_X = 1481.0521;
static const Float:LOGIN_CAM_Y = -1770.5177;
static const Float:LOGIN_CAM_Z = 40.0;

stock Account_MakeSalt(dest[], size)
{
    static const alphabet[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    new count = strlen(alphabet);
    new limit = (size - 1 < 16) ? size - 1 : 16;

    for (new i = 0; i < limit; i++)
    {
        dest[i] = alphabet[random(count)];
    }
    dest[limit] = EOS;
    return 1;
}

stock Account_Hash(const password[], const salt[], dest[], size)
{
    // SHA256_Hash — не устаревший псевдоним того же натива SHA256_PassHash.
    SHA256_Hash(password, salt, dest, size);
    return 1;
}

// Возвращает id аккаунта или 0.
stock Account_Exists(const name[])
{
    new safeName[MAX_PLAYER_NAME * 2 + 1], query[160], id = 0;
    DB_Escape(name, safeName, sizeof(safeName));
    format(query, sizeof(query), "SELECT id FROM accounts WHERE name = '%s' LIMIT 1;", safeName);

    new DBResult:result = RP_DB_Query(gDB, query);
    if (_:result != 0)
    {
        if (RP_DB_RowCount(result) > 0)
        {
            id = RP_DB_FieldInt(result, "id");
        }
        RP_DB_Free(result);
    }
    return id;
}

stock Account_ShowLogin(playerid)
{
    new title[96], body[256];
    format(title, sizeof(title), "%s — вход", SERVER_NAME);
    format(body, sizeof(body),
        "{FFFFFF}С возвращением, {F2C14E}%s{FFFFFF}!\n\n\
Аккаунт найден. Введите пароль, чтобы войти в игру.\n\
Осталось попыток: {E04C4C}%d{FFFFFF}",
        gPlayer[playerid][pName], MAX_LOGIN_TRIES - gPlayer[playerid][pLoginTries]);

    ShowPlayerDialog(playerid, DIALOG_LOGIN, DIALOG_STYLE_PASSWORD, title, body, "Войти", "Выход");
    return 1;
}

stock Account_ShowRegister(playerid)
{
    new title[96], body[400];
    format(title, sizeof(title), "%s — регистрация", SERVER_NAME);
    format(body, sizeof(body),
        "{FFFFFF}Добро пожаловать, {F2C14E}%s{FFFFFF}!\n\n\
Это ролевой сервер: играйте за своего персонажа и не ломайте отыгрыш.\n\
Придумайте пароль (от 4 до 32 символов) — он понадобится при следующем входе.",
        gPlayer[playerid][pName]);

    ShowPlayerDialog(playerid, DIALOG_REGISTER, DIALOG_STYLE_PASSWORD, title, body, "Создать", "Выход");
    return 1;
}

stock Account_PrepareLoginScreen(playerid)
{
    TogglePlayerSpectating(playerid, true);
    SetPlayerCameraPos(playerid, LOGIN_CAM_X, LOGIN_CAM_Y, LOGIN_CAM_Z);
    SetPlayerCameraLookAt(playerid, LOGIN_CAM_X + 10.0, LOGIN_CAM_Y + 10.0, LOGIN_CAM_Z - 15.0);
    return 1;
}

stock Account_Register(playerid, const password[])
{
    new salt[17], hash[145];
    Account_MakeSalt(salt, sizeof(salt));
    Account_Hash(password, salt, hash, sizeof(hash));

    new safeName[MAX_PLAYER_NAME * 2 + 1], safeIP[32], query[640];
    DB_Escape(gPlayer[playerid][pName], safeName, sizeof(safeName));
    DB_Escape(gPlayer[playerid][pIP], safeIP, sizeof(safeIP));

    format(query, sizeof(query),
        "INSERT INTO accounts (name, password, salt, registered, lastlogin, lastip, skin, money, bank, x, y, z, a) \
        VALUES ('%s', '%s', '%s', %d, %d, '%s', %d, %d, %d, %f, %f, %f, %f);",
        safeName, hash, salt, gettime(), gettime(), safeIP,
        gSpawnSkins[0], START_MONEY, START_BANK,
        SPAWN_X, SPAWN_Y, SPAWN_Z, SPAWN_A);

    Database_Exec(query);

    gPlayer[playerid][pSQLID] = Database_LastInsertID();
    if (gPlayer[playerid][pSQLID] == 0)
    {
        SendError(playerid, "Не удалось создать аккаунт. Попробуйте переподключиться.");
        return 0;
    }

    gPlayer[playerid][pSkin]    = gSpawnSkins[0];
    gPlayer[playerid][pMoney]   = START_MONEY;
    gPlayer[playerid][pBank]    = START_BANK;
    gPlayer[playerid][pLevel]   = 1;
    gPlayer[playerid][pHealth]  = 100.0;
    gPlayer[playerid][pArmour]  = 0.0;
    gPlayer[playerid][pPosX]    = SPAWN_X;
    gPlayer[playerid][pPosY]    = SPAWN_Y;
    gPlayer[playerid][pPosZ]    = SPAWN_Z;
    gPlayer[playerid][pPosA]    = SPAWN_A;
    gPlayer[playerid][pInHouse] = -1;

    new logLine[128];
    format(logLine, sizeof(logLine), "%s зарегистрировался (id %d)", gPlayer[playerid][pName], gPlayer[playerid][pSQLID]);
    Database_Log("account", logLine);

    Account_FinishLogin(playerid, true);
    return 1;
}

stock bool:Account_CheckPassword(playerid, const password[])
{
    new safeName[MAX_PLAYER_NAME * 2 + 1], query[200];
    DB_Escape(gPlayer[playerid][pName], safeName, sizeof(safeName));
    format(query, sizeof(query), "SELECT password, salt FROM accounts WHERE name = '%s' LIMIT 1;", safeName);

    new bool:matches = false;
    new DBResult:result = RP_DB_Query(gDB, query);
    if (_:result != 0)
    {
        if (RP_DB_RowCount(result) > 0)
        {
            new stored[145], salt[64], hash[145];
            RP_DB_FieldString(result, "password", stored, sizeof(stored));
            RP_DB_FieldString(result, "salt", salt, sizeof(salt));
            Account_Hash(password, salt, hash, sizeof(hash));
            matches = (strcmp(hash, stored, false) == 0);
        }
        RP_DB_Free(result);
    }
    return matches;
}

stock Account_Load(playerid)
{
    new safeName[MAX_PLAYER_NAME * 2 + 1], query[200];
    DB_Escape(gPlayer[playerid][pName], safeName, sizeof(safeName));
    format(query, sizeof(query), "SELECT * FROM accounts WHERE name = '%s' LIMIT 1;", safeName);

    new DBResult:result = RP_DB_Query(gDB, query);
    if (_:result == 0)
    {
        return 0;
    }
    if (RP_DB_RowCount(result) == 0)
    {
        RP_DB_Free(result);
        return 0;
    }

    gPlayer[playerid][pSQLID]    = RP_DB_FieldInt(result, "id");
    gPlayer[playerid][pAdmin]    = RP_DB_FieldInt(result, "adminlevel");
    gPlayer[playerid][pSkin]     = RP_DB_FieldInt(result, "skin");
    gPlayer[playerid][pMoney]    = RP_DB_FieldInt(result, "money");
    gPlayer[playerid][pBank]     = RP_DB_FieldInt(result, "bank");
    gPlayer[playerid][pLevel]    = RP_DB_FieldInt(result, "level");
    gPlayer[playerid][pExp]      = RP_DB_FieldInt(result, "exp");
    gPlayer[playerid][pPlaytime] = RP_DB_FieldInt(result, "playtime");
    gPlayer[playerid][pHealth]   = RP_DB_FieldFloat(result, "health");
    gPlayer[playerid][pArmour]   = RP_DB_FieldFloat(result, "armour");
    gPlayer[playerid][pPosX]     = RP_DB_FieldFloat(result, "x");
    gPlayer[playerid][pPosY]     = RP_DB_FieldFloat(result, "y");
    gPlayer[playerid][pPosZ]     = RP_DB_FieldFloat(result, "z");
    gPlayer[playerid][pPosA]     = RP_DB_FieldFloat(result, "a");
    gPlayer[playerid][pInterior] = RP_DB_FieldInt(result, "interior");
    gPlayer[playerid][pWorld]    = RP_DB_FieldInt(result, "world");
    gPlayer[playerid][pFaction]  = RP_DB_FieldInt(result, "faction");
    gPlayer[playerid][pRank]     = RP_DB_FieldInt(result, "rank");
    gPlayer[playerid][pJob]      = RP_DB_FieldInt(result, "job");
    gPlayer[playerid][pWanted]   = RP_DB_FieldInt(result, "wanted");
    gPlayer[playerid][pJailTime] = RP_DB_FieldInt(result, "jailtime");
    gPlayer[playerid][pPhone]    = RP_DB_FieldInt(result, "phone");
    gPlayer[playerid][pMuted]    = RP_DB_FieldInt(result, "muted");
    gPlayer[playerid][pWarnings] = RP_DB_FieldInt(result, "warnings");

    RP_DB_Free(result);

    if (gPlayer[playerid][pLevel] < 1)
    {
        gPlayer[playerid][pLevel] = 1;
    }

    // Значения из базы индексируют таблицы фракций и рангов — держим их в границах.
    if (gPlayer[playerid][pFaction] < 0 || gPlayer[playerid][pFaction] > FACTION_MAX)
    {
        gPlayer[playerid][pFaction] = FACTION_NONE;
    }
    if (gPlayer[playerid][pRank] < 0 || gPlayer[playerid][pRank] > 5)
    {
        gPlayer[playerid][pRank] = 0;
    }
    if (gPlayer[playerid][pJob] < 0 || gPlayer[playerid][pJob] > JOB_MAX)
    {
        gPlayer[playerid][pJob] = JOB_NONE;
    }
    if (gPlayer[playerid][pAdmin] < 0 || gPlayer[playerid][pAdmin] > ADMIN_OWNER)
    {
        gPlayer[playerid][pAdmin] = 0;
    }
    gPlayer[playerid][pJobStep] = -1;
    if (gPlayer[playerid][pHealth] <= 0.0)
    {
        gPlayer[playerid][pHealth] = 100.0;
    }
    if (gPlayer[playerid][pPosX] == 0.0 && gPlayer[playerid][pPosY] == 0.0)
    {
        gPlayer[playerid][pPosX] = SPAWN_X;
        gPlayer[playerid][pPosY] = SPAWN_Y;
        gPlayer[playerid][pPosZ] = SPAWN_Z;
        gPlayer[playerid][pPosA] = SPAWN_A;
    }
    return 1;
}

stock Account_Save(playerid)
{
    if (!gPlayer[playerid][pLogged] || gPlayer[playerid][pSQLID] == 0)
    {
        return 0;
    }

    // Живую позицию берём только у заспавненного игрока.
    if (gPlayer[playerid][pSpawned] && !gPlayer[playerid][pInjured])
    {
        new Float:x, Float:y, Float:z, Float:a;
        GetPlayerPos(playerid, x, y, z);
        GetPlayerFacingAngle(playerid, a);
        if (!(x == 0.0 && y == 0.0 && z == 0.0))
        {
            gPlayer[playerid][pPosX] = x;
            gPlayer[playerid][pPosY] = y;
            gPlayer[playerid][pPosZ] = z;
            gPlayer[playerid][pPosA] = a;
            gPlayer[playerid][pInterior] = GetPlayerInterior(playerid);
            gPlayer[playerid][pWorld] = GetPlayerVirtualWorld(playerid);
        }

        new Float:health, Float:armour;
        GetPlayerHealth(playerid, health);
        GetPlayerArmour(playerid, armour);
        gPlayer[playerid][pHealth] = health;
        gPlayer[playerid][pArmour] = armour;
        gPlayer[playerid][pSkin] = GetPlayerSkin(playerid);
    }

    new safeIP[32], query[768];
    DB_Escape(gPlayer[playerid][pIP], safeIP, sizeof(safeIP));

    format(query, sizeof(query),
        "UPDATE accounts SET lastlogin = %d, lastip = '%s', adminlevel = %d, skin = %d, money = %d, bank = %d, \
        level = %d, exp = %d, playtime = %d, health = %f, armour = %f, x = %f, y = %f, z = %f, a = %f, \
        interior = %d, world = %d, faction = %d, rank = %d, job = %d, wanted = %d, jailtime = %d, \
        phone = %d, muted = %d, warnings = %d WHERE id = %d;",
        gettime(), safeIP, gPlayer[playerid][pAdmin], gPlayer[playerid][pSkin],
        gPlayer[playerid][pMoney], gPlayer[playerid][pBank],
        gPlayer[playerid][pLevel], gPlayer[playerid][pExp], gPlayer[playerid][pPlaytime],
        gPlayer[playerid][pHealth], gPlayer[playerid][pArmour],
        gPlayer[playerid][pPosX], gPlayer[playerid][pPosY], gPlayer[playerid][pPosZ], gPlayer[playerid][pPosA],
        gPlayer[playerid][pInterior], gPlayer[playerid][pWorld],
        gPlayer[playerid][pFaction], gPlayer[playerid][pRank], gPlayer[playerid][pJob],
        gPlayer[playerid][pWanted], gPlayer[playerid][pJailTime],
        gPlayer[playerid][pPhone], gPlayer[playerid][pMuted], gPlayer[playerid][pWarnings],
        gPlayer[playerid][pSQLID]);

    Database_Exec(query);
    return 1;
}

stock Account_FinishLogin(playerid, bool:freshAccount)
{
    gPlayer[playerid][pLogged] = true;
    gPlayer[playerid][pCallPartner] = INVALID_PLAYER_ID;
    gPlayer[playerid][pCuffedBy] = INVALID_PLAYER_ID;
    gPlayer[playerid][pPaydayTick] = 0;

    TogglePlayerSpectating(playerid, false);

    SetSpawnInfo(playerid, 0, gPlayer[playerid][pSkin],
        gPlayer[playerid][pPosX], gPlayer[playerid][pPosY], gPlayer[playerid][pPosZ], gPlayer[playerid][pPosA]);
    SpawnPlayer(playerid);

    Vehicle_LoadForPlayer(playerid);
    HUD_Show(playerid);

    new message[160];
    if (freshAccount)
    {
        SendClientMessage(playerid, COLOR_GREEN, "Аккаунт создан. Наберите /help, чтобы увидеть список команд.");
        format(message, sizeof(message), "{F2C14E}%s{FFFFFF} впервые появился в Лос-Сантосе.", gPlayer[playerid][pName]);
        SendGlobalMessage(COLOR_WHITE, message);
    }
    else
    {
        format(message, sizeof(message), "Вход выполнен. Отыграно: %d мин, уровень %d.",
            gPlayer[playerid][pPlaytime], gPlayer[playerid][pLevel]);
        SendClientMessage(playerid, COLOR_GREEN, message);
    }

    if (gPlayer[playerid][pAdmin] > 0)
    {
        format(message, sizeof(message), "Ваш статус: %s (уровень %d). Команды: /ahelp",
            gAdminRank[gPlayer[playerid][pAdmin]], gPlayer[playerid][pAdmin]);
        SendClientMessage(playerid, COLOR_ADMIN, message);
    }
    return 1;
}

// Проверка бана по нику или IP. Возвращает true, если игрок забанен.
stock bool:Account_IsBanned(playerid)
{
    new safeName[MAX_PLAYER_NAME * 2 + 1], safeIP[32], query[320];
    DB_Escape(gPlayer[playerid][pName], safeName, sizeof(safeName));
    DB_Escape(gPlayer[playerid][pIP], safeIP, sizeof(safeIP));

    format(query, sizeof(query),
        "SELECT reason, admin, expires FROM bans WHERE (name = '%s' OR (ip <> '' AND ip = '%s')) \
        AND (expires = 0 OR expires > %d) LIMIT 1;",
        safeName, safeIP, gettime());

    new bool:banned = false;
    new DBResult:result = RP_DB_Query(gDB, query);
    if (_:result != 0)
    {
        if (RP_DB_RowCount(result) > 0)
        {
            new reason[128], admin[MAX_PLAYER_NAME + 1], message[256];
            new expires = RP_DB_FieldInt(result, "expires");
            RP_DB_FieldString(result, "reason", reason, sizeof(reason));
            RP_DB_FieldString(result, "admin", admin, sizeof(admin));

            if (expires == 0)
            {
                format(message, sizeof(message), "Вы забанены навсегда. Причина: %s (админ: %s)", reason, admin);
            }
            else
            {
                new left[32];
                FormatDuration(expires - gettime(), left, sizeof(left));
                format(message, sizeof(message), "Вы забанены. Причина: %s (админ: %s). Осталось: %s", reason, admin, left);
            }
            SendClientMessage(playerid, COLOR_RED, message);
            banned = true;
        }
        RP_DB_Free(result);
    }
    return banned;
}
