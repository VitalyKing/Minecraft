/*
    ============================================================================
      Los Santos Roleplay — ролевой игровой режим для open.mp / SA-MP 0.3.7
    ============================================================================

      Хранилище: встроенный SQLite (плагины не нужны).
      Сборка:    ./scripts/build.sh
      Запуск:    ./scripts/run.sh   или   docker compose up -d

      Модули лежат в gamemodes/modules/.
    ============================================================================
*/

#define SAMP_COMPAT
#include <open.mp>

#pragma tabsize 0
#pragma dynamic 8192

// --- Ядро -------------------------------------------------------------------
#include "modules/core/compat.inc"
#include "modules/core/defines.inc"
#include "modules/core/enums.inc"
#include "modules/core/vars.inc"
#include "modules/core/commands.inc"
#include "modules/core/utils.inc"

// --- Системы ----------------------------------------------------------------
#include "modules/systems/database.inc"
#include "modules/systems/account.inc"
#include "modules/systems/chat.inc"
#include "modules/systems/money.inc"
#include "modules/systems/vehicles.inc"
#include "modules/systems/houses.inc"
#include "modules/systems/factions.inc"
#include "modules/systems/jobs.inc"
#include "modules/systems/phone.inc"
#include "modules/systems/death.inc"
#include "modules/systems/hud.inc"
#include "modules/systems/anticheat.inc"
#include "modules/systems/admin.inc"

// --- Команды ----------------------------------------------------------------
#include "modules/systems/cmd_player.inc"
#include "modules/systems/cmd_admin.inc"

// ============================================================================
//  Точка входа
// ============================================================================

main()
{
    new banner[96];
    format(banner, sizeof(banner), "  %s v%s", SERVER_NAME, GM_VERSION);

    print(" ");
    print(banner);
    print("  Ролевой режим загружен.");
    print(" ");
}

// ============================================================================
//  Жизненный цикл режима
// ============================================================================

public OnGameModeInit()
{
    new modeText[48];
    format(modeText, sizeof(modeText), "Roleplay %s", GM_VERSION);
    SetGameModeText(modeText);
    ShowPlayerMarkers(PLAYER_MARKERS_MODE_OFF);
    ShowNameTags(true);
    SetNameTagDrawDistance(25.0);
    DisableInteriorEnterExits();
    EnableStuntBonusForAll(false);
    SetWeather(2);
    SetWorldTime(12);
    UsePlayerPedAnims();
    ManualVehicleEngineAndLights();

    Vehicle_ResetSlots();

    if (!Database_Open())
    {
        return 0;
    }

    House_LoadAll();
    Vehicle_LoadAll();
    World_CreateLandmarks();

    for (new i = 0; i < sizeof(gSpawnSkins); i++)
    {
        AddPlayerClass(gSpawnSkins[i], SPAWN_X, SPAWN_Y, SPAWN_Z, SPAWN_A, WEAPON_FIST, 0, WEAPON_FIST, 0, WEAPON_FIST, 0);
    }

    SetTimer("Timer_Second", 1000, true);
    SetTimer("Timer_Minute", 60000, true);

    print("[Режим] Инициализация завершена.");
    return 1;
}

public OnGameModeExit()
{
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i) && gPlayer[i][pLogged])
        {
            Account_Save(i);
        }
    }

    Vehicle_SaveAll();
    Database_Close();

    print("[Режим] Данные сохранены, выключаюсь.");
    return 1;
}

// Пикапы и вывески ключевых мест.
stock World_CreateLandmarks()
{
    CreatePickup(1274, 23, BANK_X, BANK_Y, BANK_Z, 0);
    Create3DTextLabel("{63C46A}Банк Лос-Сантоса{FFFFFF}\n/bank", COLOR_WHITE,
        BANK_X, BANK_Y, BANK_Z + 0.4, 15.0, 0, true);

    CreatePickup(1239, 23, DEALERSHIP_X, DEALERSHIP_Y, DEALERSHIP_Z, 0);
    Create3DTextLabel("{F2C14E}Автосалон{FFFFFF}\n/buycar", COLOR_WHITE,
        DEALERSHIP_X, DEALERSHIP_Y, DEALERSHIP_Z + 0.4, 15.0, 0, true);

    CreatePickup(1239, 23, JOBCENTER_X, JOBCENTER_Y, JOBCENTER_Z, 0);
    Create3DTextLabel("{5B9BD5}Центр занятости{FFFFFF}\n/job", COLOR_WHITE,
        JOBCENTER_X, JOBCENTER_Y, JOBCENTER_Z + 0.4, 15.0, 0, true);

    CreatePickup(1240, 23, HOSPITAL_X, HOSPITAL_Y, HOSPITAL_Z, 0);
    Create3DTextLabel("{E87C7C}Больница Всех Святых", COLOR_WHITE,
        HOSPITAL_X, HOSPITAL_Y, HOSPITAL_Z + 0.4, 15.0, 0, true);

    CreatePickup(1247, 23, PD_X, PD_Y, PD_Z, 0);
    Create3DTextLabel("{4A90D9}Департамент полиции", COLOR_WHITE,
        PD_X, PD_Y, PD_Z + 0.4, 15.0, 0, true);
    return 1;
}

// ============================================================================
//  Подключение игрока
// ============================================================================

public OnPlayerConnect(playerid)
{
    ResetPlayerData(playerid);

    GetPlayerName(playerid, gPlayer[playerid][pName], MAX_PLAYER_NAME + 1);
    GetPlayerIp(playerid, gPlayer[playerid][pIP], 16);

    new text[160];
    format(text, sizeof(text), "*** %s (%d) подключается к серверу.", gPlayer[playerid][pName], playerid);
    SendGlobalMessage(COLOR_GREY, text);

    SetPlayerColor(playerid, COLOR_WHITE);
    Account_PrepareLoginScreen(playerid);

    if (Account_IsBanned(playerid))
    {
        SetTimerEx("Admin_DelayedKick", 900, false, "i", playerid);
        return 1;
    }

    if (!IsValidRPName(gPlayer[playerid][pName]))
    {
        SendClientMessage(playerid, COLOR_RED,
            "Ник должен быть в формате Имя_Фамилия (только латиница). Смените ник и заходите снова.");
        SetTimerEx("Admin_DelayedKick", 900, false, "i", playerid);
        return 1;
    }

    SendClientMessage(playerid, COLOR_WHITE, " ");
    format(text, sizeof(text), "Добро пожаловать на {F2C14E}%s{FFFFFF}!", SERVER_NAME);
    SendClientMessage(playerid, COLOR_WHITE, text);

    if (Account_Exists(gPlayer[playerid][pName]) != 0)
    {
        Account_Load(playerid);
        Account_ShowLogin(playerid);
    }
    else
    {
        Account_ShowRegister(playerid);
    }
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    if (gPlayer[playerid][pCallPartner] != INVALID_PLAYER_ID)
    {
        Phone_Hangup(playerid);
    }

    if (gPlayer[playerid][pCuffed] || gPlayer[playerid][pCuffedBy] != INVALID_PLAYER_ID)
    {
        gPlayer[playerid][pCuffed] = false;
        gPlayer[playerid][pCuffedBy] = INVALID_PLAYER_ID;
    }

    Account_Save(playerid);
    HUD_Destroy(playerid);

    if (gPlayer[playerid][pLogged])
    {
        new text[160];
        static const causes[3][20] = {"вылетел", "вышел", "кикнут"};
        format(text, sizeof(text), "*** %s (%d) покинул сервер (%s).",
            gPlayer[playerid][pName], playerid, causes[(reason >= 0 && reason <= 2) ? reason : 1]);
        SendGlobalMessage(COLOR_GREY, text);
    }

    ResetPlayerData(playerid);
    return 1;
}

public OnPlayerRequestClass(playerid, classid)
{
    // Класс не выбирается: скин берётся из аккаунта.
    return 1;
}

public OnPlayerSpawn(playerid)
{
    if (!gPlayer[playerid][pLogged])
    {
        Account_PrepareLoginScreen(playerid);
        return 1;
    }

    gPlayer[playerid][pSpawned] = true;
    gPlayer[playerid][pSpawnTick] = GetTickCount();

    SetPlayerSkin(playerid, gPlayer[playerid][pSkin]);
    SetPlayerInterior(playerid, gPlayer[playerid][pInterior]);
    SetPlayerVirtualWorld(playerid, gPlayer[playerid][pWorld]);
    SetPlayerPos(playerid, gPlayer[playerid][pPosX], gPlayer[playerid][pPosY], gPlayer[playerid][pPosZ]);
    SetPlayerFacingAngle(playerid, gPlayer[playerid][pPosA]);

    SetPlayerHealth(playerid, gPlayer[playerid][pHealth]);
    SetPlayerArmour(playerid, gPlayer[playerid][pArmour]);
    SetPlayerScore(playerid, gPlayer[playerid][pLevel]);
    SetPlayerWantedLevel(playerid, gPlayer[playerid][pWanted]);
    SetPlayerCash(playerid, gPlayer[playerid][pMoney]);

    if (gPlayer[playerid][pFaction] != FACTION_NONE && gPlayer[playerid][pDuty])
    {
        SetPlayerColor(playerid, gFaction[gPlayer[playerid][pFaction]][fColour]);
    }

    if (gPlayer[playerid][pJailTime] > 0)
    {
        Jail_Put(playerid, gPlayer[playerid][pJailTime]);
    }

    if (gPlayer[playerid][pInjured])
    {
        SetPlayerHealth(playerid, 25.0);
        TogglePlayerControllable(playerid, false);
        ApplyAnimation(playerid, "CRACK", "crckidle2", 4.0, true, false, false, true, 0, SYNC_ALL);
    }

    HUD_Show(playerid);
    return 1;
}

public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
    SendDeathMessage(killerid, playerid, reason);

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    gPlayer[playerid][pPosX] = x;
    gPlayer[playerid][pPosY] = y;
    gPlayer[playerid][pPosZ] = z;

    gPlayer[playerid][pHealth] = 25.0;
    gPlayer[playerid][pArmour] = 0.0;

    if (killerid != INVALID_PLAYER_ID && gPlayer[killerid][pLogged])
    {
        if (gPlayer[killerid][pWanted] < 6)
        {
            Faction_SetWanted(killerid, gPlayer[killerid][pWanted] + 2);
        }
    }

    Death_Wound(playerid);
    Account_Save(playerid);
    return 1;
}

// ============================================================================
//  Чат и команды
// ============================================================================

public OnPlayerText(playerid, text[])
{
    if (!gPlayer[playerid][pLogged])
    {
        SendError(playerid, "Сначала войдите в аккаунт.");
        return 0;
    }

    if (gPlayer[playerid][pMuted] > 0)
    {
        new left[32], message[128];
        FormatDuration(gPlayer[playerid][pMuted], left, sizeof(left));
        format(message, sizeof(message), "Вы заглушены. Осталось: %s", left);
        SendError(playerid, message);
        return 0;
    }

    if (gPlayer[playerid][pInjured])
    {
        SendError(playerid, "Вы без сознания и не можете говорить.");
        return 0;
    }

    // Во время звонка речь дублируется собеседнику.
    Phone_RelaySpeech(playerid, text);

    Chat_Local(playerid, text);
    return 0;
}

public OnPlayerCommandText(playerid, cmdtext[])
{
    if (!gPlayer[playerid][pLogged])
    {
        SendError(playerid, "Сначала войдите в аккаунт.");
        return 1;
    }

    if (Command_Dispatch(playerid, cmdtext))
    {
        return 1;
    }

    SendError(playerid, "Такой команды нет. Список: /help");
    return 1;
}

// ============================================================================
//  Диалоги
// ============================================================================

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    switch (dialogid)
    {
        case DIALOG_REGISTER:
        {
            if (!response)
            {
                Kick(playerid);
                return 1;
            }

            new length = strlen(inputtext);
            if (length < 4 || length > 32)
            {
                SendError(playerid, "Пароль должен быть от 4 до 32 символов.");
                Account_ShowRegister(playerid);
                return 1;
            }
            Account_Register(playerid, inputtext);
        }

        case DIALOG_LOGIN:
        {
            if (!response)
            {
                Kick(playerid);
                return 1;
            }

            if (Account_CheckPassword(playerid, inputtext))
            {
                Account_FinishLogin(playerid, false);
                return 1;
            }

            gPlayer[playerid][pLoginTries]++;
            if (gPlayer[playerid][pLoginTries] >= MAX_LOGIN_TRIES)
            {
                SendClientMessage(playerid, COLOR_RED, "Слишком много неудачных попыток входа.");
                SetTimerEx("Admin_DelayedKick", 700, false, "i", playerid);
                return 1;
            }

            SendError(playerid, "Неверный пароль.");
            Account_ShowLogin(playerid);
        }

        case DIALOG_BANK:
        {
            if (!response)
            {
                return 1;
            }

            switch (listitem)
            {
                case 0: ShowPlayerDialog(playerid, DIALOG_BANK_DEPOSIT, DIALOG_STYLE_INPUT,
                    "Внести наличные", "Введите сумму:", "Внести", "Назад");
                case 1: ShowPlayerDialog(playerid, DIALOG_BANK_WITHDRAW, DIALOG_STYLE_INPUT,
                    "Снять со счёта", "Введите сумму:", "Снять", "Назад");
                case 2: ShowPlayerDialog(playerid, DIALOG_BANK_TRANSFER, DIALOG_STYLE_INPUT,
                    "Перевод", "Введите id или ник получателя:", "Далее", "Назад");
            }
        }

        case DIALOG_BANK_DEPOSIT:
        {
            if (!response)
            {
                return Money_ShowBankMenu(playerid);
            }
            if (!IsNumericStr(inputtext))
            {
                SendError(playerid, "Нужно число.");
                return Money_ShowBankMenu(playerid);
            }
            Money_Deposit(playerid, strval(inputtext));
        }

        case DIALOG_BANK_WITHDRAW:
        {
            if (!response)
            {
                return Money_ShowBankMenu(playerid);
            }
            if (!IsNumericStr(inputtext))
            {
                SendError(playerid, "Нужно число.");
                return Money_ShowBankMenu(playerid);
            }
            Money_Withdraw(playerid, strval(inputtext));
        }

        case DIALOG_BANK_TRANSFER:
        {
            if (!response)
            {
                return Money_ShowBankMenu(playerid);
            }

            new targetid = FindPlayer(inputtext);
            if (targetid == INVALID_PLAYER_ID || targetid == playerid)
            {
                SendError(playerid, "Получатель не найден или это вы сами.");
                return Money_ShowBankMenu(playerid);
            }

            gPlayer[playerid][pDialogTarget] = targetid;
            ShowPlayerDialog(playerid, DIALOG_BANK_TRANSFER_SUM, DIALOG_STYLE_INPUT,
                "Перевод", "Введите сумму перевода:", "Отправить", "Отмена");
        }

        case DIALOG_BANK_TRANSFER_SUM:
        {
            if (!response)
            {
                return 1;
            }
            if (!IsNumericStr(inputtext))
            {
                return SendError(playerid, "Нужно число.");
            }

            new targetid = gPlayer[playerid][pDialogTarget];
            if (!IsPlayerConnected(targetid) || !gPlayer[targetid][pLogged])
            {
                return SendError(playerid, "Получатель отключился.");
            }
            Money_Transfer(playerid, targetid, strval(inputtext));
        }

        case DIALOG_BUYCAR:
        {
            if (!response)
            {
                return 1;
            }
            Vehicle_Buy(playerid, listitem);
        }

        case DIALOG_MYCARS:
        {
            if (!response)
            {
                return 1;
            }

            new slot = Vehicle_SlotByListIndex(playerid, listitem);
            if (slot == -1)
            {
                return 1;
            }

            SetPlayerCheckpoint(playerid,
                gOwnedVehicle[slot][vSpawnX], gOwnedVehicle[slot][vSpawnY], gOwnedVehicle[slot][vSpawnZ], 4.0);
            SendInfo(playerid, "Машина отмечена на карте. Продать: /sellcar [номер].");
        }

        case DIALOG_JOB_LIST:
        {
            if (!response)
            {
                return 1;
            }

            switch (listitem)
            {
                case 0: Job_Set(playerid, JOB_COURIER);
                case 1: Job_Set(playerid, JOB_TAXI);
                case 2: Job_Set(playerid, JOB_MECHANIC);
                case 3: Job_Set(playerid, JOB_NONE);
            }
        }
    }
    return 1;
}

// ============================================================================
//  Транспорт и мир
// ============================================================================

public OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
    if (newstate == PLAYER_STATE_DRIVER)
    {
        new vehicleid = GetPlayerVehicleID(playerid);

        if (!Vehicle_CanUse(playerid, vehicleid))
        {
            RemovePlayerFromVehicle(playerid);
            SendError(playerid, "Машина заперта.");
            return 1;
        }

        gPlayer[playerid][pLastVehicle] = vehicleid;

        new slot = Vehicle_GetSlot(vehicleid);
        if (slot != -1)
        {
            new text[128];
            if (gOwnedVehicle[slot][vOwnerID] == gPlayer[playerid][pSQLID])
            {
                format(text, sizeof(text), "Ваша машина. Двигатель: /engine, парковка: /park");
            }
            else
            {
                format(text, sizeof(text), "Машина принадлежит %s.", gOwnedVehicle[slot][vOwnerName]);
            }
            SendInfo(playerid, text);
        }
    }

    if (oldstate == PLAYER_STATE_DRIVER)
    {
        new slot = Vehicle_GetSlot(gPlayer[playerid][pLastVehicle]);
        if (slot != -1)
        {
            new Float:health;
            GetVehicleHealth(gPlayer[playerid][pLastVehicle], health);
            gOwnedVehicle[slot][vHealth] = health;
            Vehicle_Save(slot);
        }
        HUD_UpdateSpeed(playerid);
    }
    return 1;
}

public OnPlayerEnterCheckpoint(playerid)
{
    if (gPlayer[playerid][pJob] == JOB_COURIER && gPlayer[playerid][pJobStep] != -1)
    {
        if (!IsPlayerDriver(playerid))
        {
            SendError(playerid, "Подъезжайте к точке на машине.");
            return 1;
        }
        Job_CourierDelivered(playerid);
        return 1;
    }

    DisablePlayerCheckpoint(playerid);
    return 1;
}

public OnVehicleDeath(vehicleid, killerid)
{
    new slot = Vehicle_GetSlot(vehicleid);
    if (slot != -1)
    {
        gOwnedVehicle[slot][vHealth] = 1000.0;
        Vehicle_Save(slot);
        SetTimerEx("Vehicle_RespawnOwned", 60000, false, "i", slot);
    }
    return 1;
}

forward Vehicle_RespawnOwned(slot);
public Vehicle_RespawnOwned(slot)
{
    if (slot < 0 || slot >= gOwnedVehicleCount)
    {
        return 1;
    }

    new vehicleid = gOwnedVehicle[slot][vWorldID];
    if (vehicleid != INVALID_VEHICLE_ID)
    {
        SetVehicleToRespawn(vehicleid);
        SetVehicleHealth(vehicleid, 1000.0);
    }
    return 1;
}

// ============================================================================
//  Таймеры
// ============================================================================

forward Timer_Second();
public Timer_Second()
{
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (!IsPlayerConnected(i) || !gPlayer[i][pLogged])
        {
            continue;
        }

        AC_SyncMoney(i);
        AC_CheckHealth(i);
        AC_CheckTeleport(i);

        Death_Tick(i);
        Phone_Tick(i);
        HUD_UpdateSpeed(i);

        // Наручники держат игрока на месте.
        if (gPlayer[i][pCuffed])
        {
            new cuffer = gPlayer[i][pCuffedBy];
            if (cuffer == INVALID_PLAYER_ID || !IsPlayerConnected(cuffer))
            {
                gPlayer[i][pCuffed] = false;
                gPlayer[i][pCuffedBy] = INVALID_PLAYER_ID;
                SetPlayerSpecialAction(i, SPECIAL_ACTION_NONE);
                TogglePlayerControllable(i, true);
                SendInfo(i, "Наручники сняты: полицейского больше нет рядом.");
            }
        }
    }
    return 1;
}

forward Timer_Minute();
public Timer_Minute()
{
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (!IsPlayerConnected(i) || !gPlayer[i][pLogged])
        {
            continue;
        }

        gPlayer[i][pPlaytime]++;
        gPlayer[i][pPaydayTick]++;

        HUD_Update(i);

        if (gPlayer[i][pPaydayTick] >= PAYDAY_INTERVAL_MIN)
        {
            gPlayer[i][pPaydayTick] = 0;
            Money_Payday(i);
        }
        else if (gPlayer[i][pPlaytime] % 5 == 0)
        {
            Account_Save(i);
        }
    }

    // Мир живёт своей жизнью.
    new hour, minute, second;
    gettime(hour, minute, second);
    SetWorldTime(hour);
    return 1;
}
