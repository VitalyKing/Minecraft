/*
    Вспомогательные функции общего назначения.
*/

#if defined _rp_utils_included
    #endinput
#endif
#define _rp_utils_included

// --- Имена ------------------------------------------------------------------

stock GetName(playerid)
{
    new name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, name, sizeof(name));
    return name;
}

// Ролевое имя: Ivan_Petrov -> Ivan Petrov
stock GetRPName(playerid)
{
    new name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, name, sizeof(name));
    for (new i = 0; name[i] != EOS; i++)
    {
        if (name[i] == '_')
        {
            name[i] = ' ';
        }
    }
    return name;
}

stock bool:IsValidRPName(const name[])
{
    new underscores = 0, len = strlen(name);
    if (len < 5 || len > MAX_PLAYER_NAME)
    {
        return false;
    }
    for (new i = 0; i < len; i++)
    {
        if (name[i] == '_')
        {
            underscores++;
            if (i == 0 || i == len - 1)
            {
                return false;
            }
        }
        else if (!((name[i] >= 'a' && name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z')))
        {
            return false;
        }
    }
    return (underscores == 1);
}

// --- Форматирование ---------------------------------------------------------

// 1234567 -> "1,234,567"
stock FormatNumber(value, dest[], size)
{
    new raw[16], out[24], bool:negative = false;
    if (value < 0)
    {
        negative = true;
        value = -value;
    }
    format(raw, sizeof(raw), "%d", value);

    new len = strlen(raw), pos = 0;
    for (new i = 0; i < len; i++)
    {
        if (i > 0 && (len - i) % 3 == 0)
        {
            out[pos++] = ',';
        }
        out[pos++] = raw[i];
    }
    out[pos] = EOS;

    if (negative)
    {
        format(dest, size, "-%s", out);
    }
    else
    {
        format(dest, size, "%s", out);
    }
    return 1;
}

stock FormatMoney(value, dest[], size)
{
    new number[24];
    FormatNumber(value, number, sizeof(number));
    format(dest, size, "$%s", number);
    return 1;
}

// Секунды -> "2 ч 05 мин" / "45 сек"
stock FormatDuration(seconds, dest[], size)
{
    if (seconds >= 3600)
    {
        format(dest, size, "%d ч %02d мин", seconds / 3600, (seconds % 3600) / 60);
    }
    else if (seconds >= 60)
    {
        format(dest, size, "%d мин %02d сек", seconds / 60, seconds % 60);
    }
    else
    {
        format(dest, size, "%d сек", seconds);
    }
    return 1;
}

// --- Строки -----------------------------------------------------------------

stock bool:IsNumericStr(const str[])
{
    new i = 0;
    if (str[0] == '-' || str[0] == '+')
    {
        i = 1;
    }
    if (str[i] == EOS)
    {
        return false;
    }
    for (; str[i] != EOS; i++)
    {
        if (str[i] < '0' || str[i] > '9')
        {
            return false;
        }
    }
    return true;
}

// Экранирование для SQLite: одинарная кавычка удваивается.
stock DB_Escape(const source[], dest[], size)
{
    new pos = 0;
    for (new i = 0; source[i] != EOS && pos < size - 2; i++)
    {
        if (source[i] == '\'')
        {
            dest[pos++] = '\'';
            if (pos >= size - 1)
            {
                break;
            }
        }
        dest[pos++] = source[i];
    }
    dest[pos] = EOS;
    return pos;
}

// --- Параметры команд -------------------------------------------------------
/*
    Параметры разбираются по пробелам без внешних плагинов.
    index нумеруется с нуля.
*/

stock bool:GetParamStr(const params[], index, dest[], size)
{
    if (isnull(params))
    {
        dest[0] = EOS;
        return false;
    }

    new len = strlen(params), start = 0, current = 0;

    while (start < len && params[start] == ' ')
    {
        start++;
    }
    while (start < len)
    {
        new end = start;
        while (end < len && params[end] != ' ')
        {
            end++;
        }
        if (current == index)
        {
            new pos = 0;
            for (new i = start; i < end && pos < size - 1; i++)
            {
                dest[pos++] = params[i];
            }
            dest[pos] = EOS;
            return true;
        }
        current++;
        start = end;
        while (start < len && params[start] == ' ')
        {
            start++;
        }
    }
    dest[0] = EOS;
    return false;
}

// Весь остаток строки начиная с параметра index (для текстовых аргументов).
stock bool:GetParamRest(const params[], index, dest[], size)
{
    if (isnull(params))
    {
        dest[0] = EOS;
        return false;
    }

    new len = strlen(params), start = 0, current = 0;

    while (start < len && params[start] == ' ')
    {
        start++;
    }
    while (start < len)
    {
        if (current == index)
        {
            new pos = 0;
            for (new i = start; i < len && pos < size - 1; i++)
            {
                dest[pos++] = params[i];
            }
            dest[pos] = EOS;
            return (pos > 0);
        }
        new end = start;
        while (end < len && params[end] != ' ')
        {
            end++;
        }
        current++;
        start = end;
        while (start < len && params[start] == ' ')
        {
            start++;
        }
    }
    dest[0] = EOS;
    return false;
}

stock GetParamInt(const params[], index, defaultValue = -1)
{
    new token[16];
    if (!GetParamStr(params, index, token, sizeof(token)) || !IsNumericStr(token))
    {
        return defaultValue;
    }
    return strval(token);
}

stock CountParams(const params[])
{
    if (isnull(params))
    {
        return 0;
    }

    new len = strlen(params), count = 0, i = 0;
    while (i < len)
    {
        while (i < len && params[i] == ' ')
        {
            i++;
        }
        if (i >= len)
        {
            break;
        }
        count++;
        while (i < len && params[i] != ' ')
        {
            i++;
        }
    }
    return count;
}

// --- Поиск игроков ----------------------------------------------------------

/*
    Принимает id игрока или часть ника.
    Возвращает INVALID_PLAYER_ID, если совпадений нет или их несколько.
*/
stock FindPlayer(const token[])
{
    if (IsNumericStr(token))
    {
        new id = strval(token);
        if (id >= 0 && id < MAX_PLAYERS && IsPlayerConnected(id))
        {
            return id;
        }
        return INVALID_PLAYER_ID;
    }

    new found = INVALID_PLAYER_ID, matches = 0;
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (!IsPlayerConnected(i))
        {
            continue;
        }
        new name[MAX_PLAYER_NAME + 1];
        GetPlayerName(i, name, sizeof(name));
        if (strfind(name, token, true) != -1)
        {
            found = i;
            matches++;
        }
    }
    return (matches == 1) ? found : INVALID_PLAYER_ID;
}

// --- Рассылка сообщений -----------------------------------------------------

stock SendNearbyMessage(playerid, colour, Float:range, const message[])
{
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    new world = GetPlayerVirtualWorld(playerid), interior = GetPlayerInterior(playerid);

    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (!IsPlayerConnected(i) || !gPlayer[i][pLogged])
        {
            continue;
        }
        if (GetPlayerVirtualWorld(i) != world || GetPlayerInterior(i) != interior)
        {
            continue;
        }
        if (GetPlayerDistanceFromPoint(i, x, y, z) > range)
        {
            continue;
        }
        SendClientMessage(i, colour, message);
    }
    return 1;
}

stock SendGlobalMessage(colour, const message[])
{
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i) && gPlayer[i][pLogged])
        {
            SendClientMessage(i, colour, message);
        }
    }
    return 1;
}

stock SendFactionMessage(faction, colour, const message[])
{
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i) && gPlayer[i][pLogged] && gPlayer[i][pFaction] == faction)
        {
            SendClientMessage(i, colour, message);
        }
    }
    return 1;
}

stock SendAdminMessage(minLevel, colour, const message[])
{
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i) && gPlayer[i][pLogged] && gPlayer[i][pAdmin] >= minLevel)
        {
            SendClientMessage(i, colour, message);
        }
    }
    return 1;
}

stock SendUsage(playerid, const usage[])
{
    new message[144];
    format(message, sizeof(message), "{AFAFAF}Использование: {FFFFFF}%s", usage);
    SendClientMessage(playerid, COLOR_GREY, message);
    return 1;
}

stock SendError(playerid, const text[])
{
    new message[160];
    format(message, sizeof(message), "{E04C4C}Ошибка: {FFFFFF}%s", text);
    SendClientMessage(playerid, COLOR_WHITE, message);
    return 1;
}

stock SendInfo(playerid, const text[])
{
    new message[160];
    format(message, sizeof(message), "{5B9BD5}Инфо: {FFFFFF}%s", text);
    SendClientMessage(playerid, COLOR_WHITE, message);
    return 1;
}

stock SendSuccess(playerid, const text[])
{
    new message[160];
    format(message, sizeof(message), "{63C46A}Готово: {FFFFFF}%s", text);
    SendClientMessage(playerid, COLOR_WHITE, message);
    return 1;
}

// --- Разное -----------------------------------------------------------------

stock GetVehicleDisplayName(model, dest[], size)
{
    for (new i = 0; i < sizeof(gDealerCar); i++)
    {
        if (gDealerCar[i][dModel] == model)
        {
            format(dest, size, "%s", gDealerCar[i][dName]);
            return 1;
        }
    }
    format(dest, size, "Модель %d", model);
    return 0;
}

stock bool:IsPlayerNearPlayer(playerid, targetid, Float:range)
{
    if (!IsPlayerConnected(targetid))
    {
        return false;
    }
    if (GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(targetid))
    {
        return false;
    }
    if (GetPlayerInterior(playerid) != GetPlayerInterior(targetid))
    {
        return false;
    }

    new Float:x, Float:y, Float:z;
    GetPlayerPos(targetid, x, y, z);
    return (GetPlayerDistanceFromPoint(playerid, x, y, z) <= range);
}

stock bool:IsPlayerDriver(playerid)
{
    return (GetPlayerState(playerid) == PLAYER_STATE_DRIVER);
}

stock Float:GetVehicleSpeed(vehicleid)
{
    new Float:vx, Float:vy, Float:vz;
    GetVehicleVelocity(vehicleid, vx, vy, vz);
    // 1 единица скорости SA-MP ~ 180 км/ч
    return floatsqroot(vx * vx + vy * vy + vz * vz) * 180.0;
}

stock GivePlayerCash(playerid, amount)
{
    gPlayer[playerid][pMoney] += amount;
    if (gPlayer[playerid][pMoney] < 0)
    {
        gPlayer[playerid][pMoney] = 0;
    }
    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, gPlayer[playerid][pMoney]);
    gPlayer[playerid][pLastMoney] = gPlayer[playerid][pMoney];
    return gPlayer[playerid][pMoney];
}

stock SetPlayerCash(playerid, amount)
{
    gPlayer[playerid][pMoney] = (amount < 0) ? 0 : amount;
    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, gPlayer[playerid][pMoney]);
    gPlayer[playerid][pLastMoney] = gPlayer[playerid][pMoney];
    return gPlayer[playerid][pMoney];
}

stock GiveExperience(playerid, amount)
{
    gPlayer[playerid][pExp] += amount;
    while (gPlayer[playerid][pExp] >= EXP_PER_LEVEL * gPlayer[playerid][pLevel]
        && gPlayer[playerid][pLevel] < MAX_LEVEL)
    {
        gPlayer[playerid][pExp] -= EXP_PER_LEVEL * gPlayer[playerid][pLevel];
        gPlayer[playerid][pLevel]++;

        new message[128];
        format(message, sizeof(message), "{F2C14E}Новый уровень! {FFFFFF}Теперь вы %d уровня.", gPlayer[playerid][pLevel]);
        SendClientMessage(playerid, COLOR_WHITE, message);
        SetPlayerScore(playerid, gPlayer[playerid][pLevel]);
    }
    return 1;
}

stock ResetPlayerData(playerid)
{
    new empty[E_PLAYER];
    gPlayer[playerid] = empty;
    gPlayer[playerid][pCallPartner] = INVALID_PLAYER_ID;
    gPlayer[playerid][pCuffedBy] = INVALID_PLAYER_ID;
    gPlayer[playerid][pInHouse] = -1;
    gPlayer[playerid][pJobStep] = -1;
    gPlayer[playerid][pLastVehicle] = INVALID_VEHICLE_ID;
    gPlayer[playerid][pSkin] = gSpawnSkins[0];
    return 1;
}
