/*
    Администрирование: наказания, телепорты, управление игроками.
*/

#if defined _rp_admin_included
    #endinput
#endif
#define _rp_admin_included

stock bool:Admin_Check(playerid, level)
{
    if (gPlayer[playerid][pAdmin] < level)
    {
        SendError(playerid, "У вас недостаточно прав для этой команды.");
        return false;
    }
    return true;
}

stock Admin_Announce(playerid, const action[], const targetName[], const reason[])
{
    new text[224];
    format(text, sizeof(text), "[Админ] %s %s игрока %s. Причина: %s",
        gAdminRank[gPlayer[playerid][pAdmin]], action, targetName, reason);
    SendGlobalMessage(COLOR_ADMIN, text);

    format(text, sizeof(text), "%s: %s -> %s (%s)", action, GetName(playerid), targetName, reason);
    Database_Log("admin", text);
    return 1;
}

stock Admin_Kick(playerid, targetid, const reason[])
{
    new targetName[MAX_PLAYER_NAME + 1];
    format(targetName, sizeof(targetName), "%s", gPlayer[targetid][pName]);

    Admin_Announce(playerid, "выгнал", targetName, reason);
    Account_Save(targetid);

    new text[160];
    format(text, sizeof(text), "Вы были кикнуты администратором %s. Причина: %s", GetName(playerid), reason);
    SendClientMessage(targetid, COLOR_RED, text);

    SetTimerEx("Admin_DelayedKick", 700, false, "i", targetid);
    return 1;
}

forward Admin_DelayedKick(playerid);
public Admin_DelayedKick(playerid)
{
    if (IsPlayerConnected(playerid))
    {
        Kick(playerid);
    }
    return 1;
}

stock Admin_Ban(playerid, targetid, minutes, const reason[])
{
    new targetName[MAX_PLAYER_NAME + 1];
    format(targetName, sizeof(targetName), "%s", gPlayer[targetid][pName]);

    new expires = (minutes <= 0) ? 0 : gettime() + minutes * 60;

    new safeName[MAX_PLAYER_NAME * 2 + 1], safeIP[32], safeReason[256], safeAdmin[MAX_PLAYER_NAME * 2 + 1], query[768];
    DB_Escape(targetName, safeName, sizeof(safeName));
    DB_Escape(gPlayer[targetid][pIP], safeIP, sizeof(safeIP));
    DB_Escape(reason, safeReason, sizeof(safeReason));
    DB_Escape(gPlayer[playerid][pName], safeAdmin, sizeof(safeAdmin));

    format(query, sizeof(query),
        "INSERT INTO bans (name, ip, reason, admin, date, expires) VALUES ('%s', '%s', '%s', '%s', %d, %d);",
        safeName, safeIP, safeReason, safeAdmin, gettime(), expires);
    Database_Exec(query);

    new action[64];
    if (minutes <= 0)
    {
        format(action, sizeof(action), "забанил навсегда");
    }
    else
    {
        format(action, sizeof(action), "забанил на %d мин", minutes);
    }
    Admin_Announce(playerid, action, targetName, reason);

    Account_Save(targetid);

    new text[192];
    format(text, sizeof(text), "Вы забанены администратором %s. Причина: %s", GetName(playerid), reason);
    SendClientMessage(targetid, COLOR_RED, text);

    SetTimerEx("Admin_DelayedKick", 700, false, "i", targetid);
    return 1;
}

stock Admin_Unban(playerid, const name[])
{
    new safeName[MAX_PLAYER_NAME * 2 + 1], query[200];
    DB_Escape(name, safeName, sizeof(safeName));
    format(query, sizeof(query), "DELETE FROM bans WHERE name = '%s';", safeName);
    Database_Exec(query);

    new text[160];
    format(text, sizeof(text), "Бан для %s снят (если он существовал).", name);
    SendSuccess(playerid, text);

    format(text, sizeof(text), "%s разбанил %s", GetName(playerid), name);
    Database_Log("admin", text);
    return 1;
}

stock Admin_Mute(playerid, targetid, minutes, const reason[])
{
    if (minutes <= 0)
    {
        minutes = 5;
    }

    gPlayer[targetid][pMuted] = minutes * 60;
    Account_Save(targetid);

    new action[48], targetName[MAX_PLAYER_NAME + 1];
    format(targetName, sizeof(targetName), "%s", gPlayer[targetid][pName]);
    format(action, sizeof(action), "заглушил на %d мин", minutes);
    Admin_Announce(playerid, action, targetName, reason);
    return 1;
}

stock Admin_Warn(playerid, targetid, const reason[])
{
    gPlayer[targetid][pWarnings]++;
    Account_Save(targetid);

    new targetName[MAX_PLAYER_NAME + 1], action[48];
    format(targetName, sizeof(targetName), "%s", gPlayer[targetid][pName]);
    format(action, sizeof(action), "выдал предупреждение (%d/3)", gPlayer[targetid][pWarnings]);
    Admin_Announce(playerid, action, targetName, reason);

    if (gPlayer[targetid][pWarnings] >= 3)
    {
        gPlayer[targetid][pWarnings] = 0;
        Admin_Ban(playerid, targetid, 60 * 24, "3 предупреждения");
    }
    return 1;
}

stock Admin_Goto(playerid, targetid)
{
    new Float:x, Float:y, Float:z;
    GetPlayerPos(targetid, x, y, z);

    if (IsPlayerInAnyVehicle(playerid))
    {
        SetVehiclePos(GetPlayerVehicleID(playerid), x + 2.0, y + 2.0, z);
        LinkVehicleToInterior(GetPlayerVehicleID(playerid), GetPlayerInterior(targetid));
        SetVehicleVirtualWorld(GetPlayerVehicleID(playerid), GetPlayerVirtualWorld(targetid));
    }
    else
    {
        SetPlayerPos(playerid, x + 2.0, y + 2.0, z);
    }

    SetPlayerInterior(playerid, GetPlayerInterior(targetid));
    SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(targetid));

    new text[128];
    format(text, sizeof(text), "Вы телепортировались к %s.", GetName(targetid));
    SendSuccess(playerid, text);
    return 1;
}

stock Admin_GetHere(playerid, targetid)
{
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    SetPlayerPos(targetid, x + 2.0, y + 2.0, z);
    SetPlayerInterior(targetid, GetPlayerInterior(playerid));
    SetPlayerVirtualWorld(targetid, GetPlayerVirtualWorld(playerid));

    new text[128];
    format(text, sizeof(text), "Вас телепортировал к себе %s.", GetName(playerid));
    SendClientMessage(targetid, COLOR_ADMIN, text);

    format(text, sizeof(text), "Вы телепортировали к себе %s.", GetName(targetid));
    SendSuccess(playerid, text);
    return 1;
}

stock Admin_SetLevel(playerid, targetid, level)
{
    if (level < 0 || level > ADMIN_OWNER)
    {
        return SendError(playerid, "Уровень: от 0 до 5.");
    }
    if (level >= gPlayer[playerid][pAdmin] && gPlayer[playerid][pAdmin] != ADMIN_OWNER)
    {
        return SendError(playerid, "Нельзя выдать уровень выше или равный своему.");
    }

    gPlayer[targetid][pAdmin] = level;
    Account_Save(targetid);

    new text[160];
    format(text, sizeof(text), "%s назначил вам админ-уровень %d (%s).",
        GetName(playerid), level, gAdminRank[level]);
    SendClientMessage(targetid, COLOR_ADMIN, text);

    format(text, sizeof(text), "%s теперь %s.", GetName(targetid), gAdminRank[level]);
    SendSuccess(playerid, text);

    format(text, sizeof(text), "%s выдал %s админ-уровень %d", GetName(playerid), GetName(targetid), level);
    Database_Log("admin", text);
    return 1;
}

stock Admin_ToggleDuty(playerid)
{
    gPlayer[playerid][pAdminDuty] = !gPlayer[playerid][pAdminDuty];

    new text[160];
    if (gPlayer[playerid][pAdminDuty])
    {
        SetPlayerHealth(playerid, 100.0);
        SetPlayerColor(playerid, COLOR_ADMIN);
        format(text, sizeof(text), "[Админ] %s %s вышел на дежурство.",
            gAdminRank[gPlayer[playerid][pAdmin]], GetName(playerid));
    }
    else
    {
        SetPlayerColor(playerid, COLOR_WHITE);
        format(text, sizeof(text), "[Админ] %s %s ушёл с дежурства.",
            gAdminRank[gPlayer[playerid][pAdmin]], GetName(playerid));
    }

    SendGlobalMessage(COLOR_ADMIN, text);
    return 1;
}

stock Admin_ShowOnline(playerid)
{
    new text[160], count = 0;
    SendClientMessage(playerid, COLOR_ADMIN, "--- Администрация в сети ---");

    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (!IsPlayerConnected(i) || !gPlayer[i][pLogged] || gPlayer[i][pAdmin] == 0)
        {
            continue;
        }
        format(text, sizeof(text), "  %s %s (%d) — %s",
            gAdminRank[gPlayer[i][pAdmin]], GetName(i), i,
            gPlayer[i][pAdminDuty] ? "на дежурстве" : "не на дежурстве");
        SendClientMessage(playerid, COLOR_WHITE, text);
        count++;
    }

    if (count == 0)
    {
        SendClientMessage(playerid, COLOR_GREY, "  Никого нет.");
    }
    return 1;
}

stock Admin_ShowPlayers(playerid)
{
    new text[160], count = 0;
    SendClientMessage(playerid, COLOR_BLUE, "--- Игроки в сети ---");

    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (!IsPlayerConnected(i) || !gPlayer[i][pLogged])
        {
            continue;
        }
        format(text, sizeof(text), "  [%d] %s — уровень %d, %s",
            i, GetRPName(i), gPlayer[i][pLevel], gFaction[gPlayer[i][pFaction]][fName]);
        SendClientMessage(playerid, COLOR_WHITE, text);
        count++;
    }

    format(text, sizeof(text), "Всего в сети: %d", count);
    SendClientMessage(playerid, COLOR_GREY, text);
    return 1;
}
