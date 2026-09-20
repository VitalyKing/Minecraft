/*
    Ролевой чат: локальная речь, /me, /do, крик, шёпот и OOC-каналы.
*/

#if defined _rp_chat_included
    #endinput
#endif
#define _rp_chat_included

stock Chat_Local(playerid, const text[])
{
    new message[192];
    format(message, sizeof(message), "%s говорит: %s", GetRPName(playerid), text);
    SendNearbyMessage(playerid, COLOR_WHITE, CHAT_RANGE_NORMAL, message);

    // Дальние слушатели видят приглушённую реплику.
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    new world = GetPlayerVirtualWorld(playerid), interior = GetPlayerInterior(playerid);

    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (!IsPlayerConnected(i) || !gPlayer[i][pLogged] || i == playerid)
        {
            continue;
        }
        if (GetPlayerVirtualWorld(i) != world || GetPlayerInterior(i) != interior)
        {
            continue;
        }
        new Float:distance = GetPlayerDistanceFromPoint(i, x, y, z);
        if (distance > CHAT_RANGE_NORMAL && distance <= CHAT_RANGE_NORMAL * 1.6)
        {
            SendClientMessage(i, COLOR_DARKGREY, message);
        }
    }
    return 1;
}

stock Chat_Shout(playerid, const text[])
{
    new message[192];
    format(message, sizeof(message), "%s кричит: %s!", GetRPName(playerid), text);
    SendNearbyMessage(playerid, COLOR_SHOUT, CHAT_RANGE_SHOUT, message);
    return 1;
}

stock Chat_Low(playerid, const text[])
{
    new message[192];
    format(message, sizeof(message), "%s говорит тихо: %s", GetRPName(playerid), text);
    SendNearbyMessage(playerid, COLOR_GREY, CHAT_RANGE_LOW, message);
    return 1;
}

stock Chat_Whisper(playerid, targetid, const text[])
{
    new message[192];
    format(message, sizeof(message), "%s шепчет вам: %s", GetRPName(playerid), text);
    SendClientMessage(targetid, COLOR_WHISPER, message);

    format(message, sizeof(message), "Вы шепчете %s: %s", GetRPName(targetid), text);
    SendClientMessage(playerid, COLOR_WHISPER, message);

    // Окружающие видят сам факт шёпота.
    format(message, sizeof(message), "* %s шепчет что-то на ухо %s.", GetRPName(playerid), GetRPName(targetid));
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    new world = GetPlayerVirtualWorld(playerid), interior = GetPlayerInterior(playerid);

    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (!IsPlayerConnected(i) || !gPlayer[i][pLogged] || i == playerid || i == targetid)
        {
            continue;
        }
        if (GetPlayerVirtualWorld(i) != world || GetPlayerInterior(i) != interior)
        {
            continue;
        }
        if (GetPlayerDistanceFromPoint(i, x, y, z) <= CHAT_RANGE_WHISPER)
        {
            SendClientMessage(i, COLOR_ME, message);
        }
    }
    return 1;
}

stock Chat_Me(playerid, const text[])
{
    new message[192];
    format(message, sizeof(message), "* %s %s", GetRPName(playerid), text);
    SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, message);
    return 1;
}

stock Chat_Do(playerid, const text[])
{
    new message[192];
    format(message, sizeof(message), "* %s (( %s ))", text, GetRPName(playerid));
    SendNearbyMessage(playerid, COLOR_DO, CHAT_RANGE_ACTION, message);
    return 1;
}

stock Chat_TryAction(playerid, const text[])
{
    new message[192];
    format(message, sizeof(message), "* %s %s", GetRPName(playerid), text);
    SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, message);

    if (random(100) < 50)
    {
        format(message, sizeof(message), "** Попытка удалась.");
    }
    else
    {
        format(message, sizeof(message), "** Попытка провалилась.");
    }
    SendNearbyMessage(playerid, COLOR_DO, CHAT_RANGE_ACTION, message);
    return 1;
}

stock Chat_LocalOOC(playerid, const text[])
{
    new message[192];
    format(message, sizeof(message), "(( %s: %s ))", GetName(playerid), text);
    SendNearbyMessage(playerid, COLOR_OOC, CHAT_RANGE_ACTION, message);
    return 1;
}

stock Chat_GlobalOOC(playerid, const text[])
{
    new message[192];
    format(message, sizeof(message), "(( [OOC] %s: %s ))", GetName(playerid), text);
    SendGlobalMessage(COLOR_OOC, message);
    return 1;
}

stock Chat_Radio(playerid, const text[])
{
    new faction = gPlayer[playerid][pFaction];
    if (faction == FACTION_NONE)
    {
        return SendError(playerid, "Вы не состоите во фракции.");
    }

    new message[224];
    format(message, sizeof(message), "** [Рация %s] %s %s: %s **",
        gFaction[faction][fName],
        gFactionRank[faction][gPlayer[playerid][pRank]],
        GetRPName(playerid), text);

    SendFactionMessage(faction, gFaction[faction][fRadioColour], message);
    return 1;
}

stock Chat_Megaphone(playerid, const text[])
{
    new message[224];
    format(message, sizeof(message), "[Громкоговоритель] %s: %s!", GetRPName(playerid), text);
    SendNearbyMessage(playerid, COLOR_YELLOW, CHAT_RANGE_SHOUT * 1.5, message);
    return 1;
}

stock Chat_PM(playerid, targetid, const text[])
{
    new message[224];
    format(message, sizeof(message), "(( ЛС от %s (%d): %s ))", GetName(playerid), playerid, text);
    SendClientMessage(targetid, COLOR_PINK, message);

    format(message, sizeof(message), "(( ЛС для %s (%d): %s ))", GetName(targetid), targetid, text);
    SendClientMessage(playerid, COLOR_PINK, message);

    format(message, sizeof(message), "[ЛС] %s -> %s: %s", GetName(playerid), GetName(targetid), text);
    SendAdminMessage(ADMIN_ADMIN, COLOR_DARKGREY, message);
    return 1;
}

stock Chat_AdminChat(playerid, const text[])
{
    new message[224];
    format(message, sizeof(message), "[A] %s %s: %s",
        gAdminRank[gPlayer[playerid][pAdmin]], GetName(playerid), text);
    SendAdminMessage(ADMIN_MODERATOR, COLOR_ADMIN, message);
    return 1;
}
