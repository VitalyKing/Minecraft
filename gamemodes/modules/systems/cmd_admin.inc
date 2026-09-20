/*
    Команды администрации.
*/

#if defined _rp_cmd_admin_included
    #endinput
#endif
#define _rp_cmd_admin_included

CMD:ahelp(playerid, params[])
{
    #pragma unused params

    if (!Admin_Check(playerid, ADMIN_MODERATOR))
    {
        return 1;
    }

    SendClientMessage(playerid, COLOR_ADMIN, "--- Команды администрации ---");
    SendClientMessage(playerid, COLOR_WHITE, "1: /a /admins /players /goto /gethere /freeze /unfreeze /mute /warn /kick");
    SendClientMessage(playerid, COLOR_WHITE, "2: /ban /unban /sethp /setarmour /setskin /setwanted /jail /unjail /ann");
    SendClientMessage(playerid, COLOR_WHITE, "3: /givemoney /setmoney /setlevel /setjob /setfaction /veh");
    SendClientMessage(playerid, COLOR_WHITE, "4: /setadmin /createhouse /saveall /aduty");
    return 1;
}

CMD:a(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_MODERATOR))
    {
        return 1;
    }
    if (isnull(params))
    {
        return SendUsage(playerid, "/a [текст] — чат администрации");
    }
    return Chat_AdminChat(playerid, params);
}

CMD:aduty(playerid, params[])
{
    #pragma unused params

    if (!Admin_Check(playerid, ADMIN_MODERATOR))
    {
        return 1;
    }
    return Admin_ToggleDuty(playerid);
}

CMD:admins(playerid, params[])
{
    #pragma unused params
    return Admin_ShowOnline(playerid);
}

CMD:players(playerid, params[])
{
    #pragma unused params
    return Admin_ShowPlayers(playerid);
}

CMD:goto(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_MODERATOR))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)))
    {
        return SendUsage(playerid, "/goto [id/ник]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    return Admin_Goto(playerid, targetid);
}

CMD:gethere(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_MODERATOR))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)))
    {
        return SendUsage(playerid, "/gethere [id/ник]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    return Admin_GetHere(playerid, targetid);
}

CMD:freeze(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_MODERATOR))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)))
    {
        return SendUsage(playerid, "/freeze [id/ник]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }

    TogglePlayerControllable(targetid, false);
    SendClientMessage(targetid, COLOR_ADMIN, "Администратор заморозил вас. Ожидайте.");
    return SendSuccess(playerid, "Игрок заморожен.");
}

CMD:unfreeze(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_MODERATOR))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)))
    {
        return SendUsage(playerid, "/unfreeze [id/ник]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }

    TogglePlayerControllable(targetid, true);
    SendClientMessage(targetid, COLOR_ADMIN, "Вас разморозили.");
    return SendSuccess(playerid, "Игрок разморожен.");
}

CMD:kick(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_MODERATOR))
    {
        return 1;
    }

    new token[16], reason[96];
    if (!GetParamStr(params, 0, token, sizeof(token)) || !GetParamRest(params, 1, reason, sizeof(reason)))
    {
        return SendUsage(playerid, "/kick [id/ник] [причина]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    if (gPlayer[targetid][pAdmin] >= gPlayer[playerid][pAdmin])
    {
        return SendError(playerid, "Нельзя применять санкции к равному или старшему.");
    }
    return Admin_Kick(playerid, targetid, reason);
}

CMD:ban(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_ADMIN))
    {
        return 1;
    }

    new token[16], reason[96];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 3
        || !GetParamRest(params, 2, reason, sizeof(reason)))
    {
        return SendUsage(playerid, "/ban [id/ник] [минут, 0 = навсегда] [причина]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    if (gPlayer[targetid][pAdmin] >= gPlayer[playerid][pAdmin])
    {
        return SendError(playerid, "Нельзя применять санкции к равному или старшему.");
    }
    return Admin_Ban(playerid, targetid, GetParamInt(params, 1, 0), reason);
}

CMD:unban(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_ADMIN))
    {
        return 1;
    }

    new name[MAX_PLAYER_NAME + 1];
    if (!GetParamStr(params, 0, name, sizeof(name)))
    {
        return SendUsage(playerid, "/unban [точный ник]");
    }
    return Admin_Unban(playerid, name);
}

CMD:mute(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_MODERATOR))
    {
        return 1;
    }

    new token[16], reason[96];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 3
        || !GetParamRest(params, 2, reason, sizeof(reason)))
    {
        return SendUsage(playerid, "/mute [id/ник] [минут] [причина]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    return Admin_Mute(playerid, targetid, GetParamInt(params, 1, 5), reason);
}

CMD:unmute(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_MODERATOR))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)))
    {
        return SendUsage(playerid, "/unmute [id/ник]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }

    gPlayer[targetid][pMuted] = 0;
    Account_Save(targetid);
    SendInfo(targetid, "С вас сняли мут.");
    return SendSuccess(playerid, "Мут снят.");
}

CMD:warn(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_MODERATOR))
    {
        return 1;
    }

    new token[16], reason[96];
    if (!GetParamStr(params, 0, token, sizeof(token)) || !GetParamRest(params, 1, reason, sizeof(reason)))
    {
        return SendUsage(playerid, "/warn [id/ник] [причина]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    return Admin_Warn(playerid, targetid, reason);
}

CMD:sethp(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_ADMIN))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 2)
    {
        return SendUsage(playerid, "/sethp [id/ник] [0-100]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }

    new value = GetParamInt(params, 1, 100);
    SetPlayerHealth(targetid, float(value));
    return SendSuccess(playerid, "Здоровье изменено.");
}

CMD:setarmour(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_ADMIN))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 2)
    {
        return SendUsage(playerid, "/setarmour [id/ник] [0-100]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }

    SetPlayerArmour(targetid, float(GetParamInt(params, 1, 0)));
    return SendSuccess(playerid, "Броня изменена.");
}

CMD:setskin(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_ADMIN))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 2)
    {
        return SendUsage(playerid, "/setskin [id/ник] [0-311]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }

    new skin = GetParamInt(params, 1, 0);
    if (skin < 0 || skin > 311)
    {
        return SendError(playerid, "Скин: от 0 до 311.");
    }

    gPlayer[targetid][pSkin] = skin;
    SetPlayerSkin(targetid, skin);
    Account_Save(targetid);
    return SendSuccess(playerid, "Скин изменён.");
}

CMD:setwanted(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_ADMIN))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 2)
    {
        return SendUsage(playerid, "/setwanted [id/ник] [0-6]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }

    Faction_SetWanted(targetid, GetParamInt(params, 1, 0));
    return SendSuccess(playerid, "Уровень розыска изменён.");
}

CMD:jail(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_MODERATOR))
    {
        return 1;
    }

    new token[16], reason[96];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 3
        || !GetParamRest(params, 2, reason, sizeof(reason)))
    {
        return SendUsage(playerid, "/jail [id/ник] [минут] [причина]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }

    new minutes = GetParamInt(params, 1, 5);
    if (minutes < 1 || minutes > 600)
    {
        return SendError(playerid, "Срок: от 1 до 600 минут.");
    }

    Jail_Put(targetid, minutes * 60);

    new targetName[MAX_PLAYER_NAME + 1], action[48];
    format(targetName, sizeof(targetName), "%s", gPlayer[targetid][pName]);
    format(action, sizeof(action), "посадил на %d мин", minutes);
    Admin_Announce(playerid, action, targetName, reason);
    return 1;
}

CMD:unjail(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_MODERATOR))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)))
    {
        return SendUsage(playerid, "/unjail [id/ник]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    if (gPlayer[targetid][pJailTime] <= 0)
    {
        return SendError(playerid, "Игрок не в тюрьме.");
    }

    Jail_Release(targetid);
    return SendSuccess(playerid, "Игрок освобождён.");
}

CMD:givemoney(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_SENIOR))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 2)
    {
        return SendUsage(playerid, "/givemoney [id/ник] [сумма]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }

    new amount = GetParamInt(params, 1, 0);
    GivePlayerCash(targetid, amount);
    Account_Save(targetid);

    new text[160], sum[24];
    FormatMoney(amount, sum, sizeof(sum));
    format(text, sizeof(text), "%s выдал %s игроку %s", GetName(playerid), sum, GetName(targetid));
    Database_Log("admin", text);

    format(text, sizeof(text), "Выдано %s игроку %s.", sum, GetName(targetid));
    return SendSuccess(playerid, text);
}

CMD:setmoney(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_HEAD))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 2)
    {
        return SendUsage(playerid, "/setmoney [id/ник] [сумма]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }

    SetPlayerCash(targetid, GetParamInt(params, 1, 0));
    Account_Save(targetid);
    return SendSuccess(playerid, "Наличные установлены.");
}

CMD:setlevel(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_SENIOR))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 2)
    {
        return SendUsage(playerid, "/setlevel [id/ник] [уровень]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }

    new level = GetParamInt(params, 1, 1);
    if (level < 1 || level > MAX_LEVEL)
    {
        return SendError(playerid, "Уровень вне допустимого диапазона.");
    }

    gPlayer[targetid][pLevel] = level;
    gPlayer[targetid][pExp] = 0;
    SetPlayerScore(targetid, level);
    Account_Save(targetid);
    return SendSuccess(playerid, "Уровень изменён.");
}

CMD:setjob(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_ADMIN))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 2)
    {
        return SendUsage(playerid, "/setjob [id/ник] [0-3]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }

    new job = GetParamInt(params, 1, 0);
    if (job < 0 || job > JOB_MAX)
    {
        return SendError(playerid, "Работа: от 0 до 3.");
    }
    return Job_Set(targetid, job);
}

CMD:setfaction(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_SENIOR))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 3)
    {
        return SendUsage(playerid, "/setfaction [id/ник] [0-4] [ранг 0-5]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    return Faction_Invite(playerid, targetid, GetParamInt(params, 1, 0), GetParamInt(params, 2, 0));
}

CMD:setadmin(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_HEAD))
    {
        return 1;
    }

    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 2)
    {
        return SendUsage(playerid, "/setadmin [id/ник] [0-5]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    return Admin_SetLevel(playerid, targetid, GetParamInt(params, 1, 0));
}

CMD:veh(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_ADMIN))
    {
        return 1;
    }
    if (CountParams(params) < 1)
    {
        return SendUsage(playerid, "/veh [модель 400-611] [цвет1] [цвет2]");
    }

    new model = GetParamInt(params, 0, 0);
    if (model < 400 || model > 611)
    {
        return SendError(playerid, "Модель: от 400 до 611.");
    }

    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);

    new vehicleid = CreateVehicle(model, x + 3.0, y + 3.0, z, a,
        GetParamInt(params, 1, 1), GetParamInt(params, 2, 1), 600);

    if (vehicleid == INVALID_VEHICLE_ID)
    {
        return SendError(playerid, "Не удалось создать машину — достигнут лимит.");
    }

    LinkVehicleToInterior(vehicleid, GetPlayerInterior(playerid));
    SetVehicleVirtualWorld(vehicleid, GetPlayerVirtualWorld(playerid));

    new text[96];
    format(text, sizeof(text), "Создана временная машина (id %d). Она исчезнет после рестарта.", vehicleid);
    return SendSuccess(playerid, text);
}

CMD:createhouse(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_HEAD))
    {
        return 1;
    }

    new description[64];
    if (CountParams(params) < 2 || !GetParamRest(params, 1, description, sizeof(description)))
    {
        return SendUsage(playerid, "/createhouse [цена] [описание]");
    }

    new price = GetParamInt(params, 0, 0);
    if (price < 1000)
    {
        return SendError(playerid, "Цена должна быть от 1000.");
    }
    return House_Create(playerid, price, description);
}

CMD:ann(playerid, params[])
{
    if (!Admin_Check(playerid, ADMIN_ADMIN))
    {
        return 1;
    }
    if (isnull(params))
    {
        return SendUsage(playerid, "/ann [текст объявления]");
    }

    new text[224];
    format(text, sizeof(text), "[Объявление] %s", params);
    SendGlobalMessage(COLOR_YELLOW, text);
    GameTextForAll("~y~Objavlenie", 3000, 5);
    return 1;
}

CMD:saveall(playerid, params[])
{
    #pragma unused params

    if (!Admin_Check(playerid, ADMIN_HEAD))
    {
        return 1;
    }

    new count = 0;
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i) && gPlayer[i][pLogged])
        {
            Account_Save(i);
            count++;
        }
    }
    Vehicle_SaveAll();

    new text[96];
    format(text, sizeof(text), "Сохранено аккаунтов: %d, транспорт тоже.", count);
    return SendSuccess(playerid, text);
}
