/*
    Команды игрока: отыгрыш, экономика, транспорт, жильё, работа, телефон.
*/

#if defined _rp_cmd_player_included
    #endinput
#endif
#define _rp_cmd_player_included

// --- Справка ----------------------------------------------------------------

CMD:help(playerid, params[])
{
    #pragma unused params

    ShowPlayerDialog(playerid, DIALOG_COMMANDS, DIALOG_STYLE_TABLIST_HEADERS,
        "Справочник команд",
        "Команда\tЧто делает\n\
/me /do /try\tОтыгрыш действий\n\
/s /l /w /b\tКрик, шёпот, тихо, OOC рядом\n\
/o /pm /r /m\tГлобальный OOC, ЛС, рация, громкоговоритель\n\
/stats /id /time\tДосье, поиск игрока, время\n\
/pay /bank /givecash\tПереводы и банк\n\
/buyphone /call /sms\tТелефон\n\
/buycar /mycars /lock /park\tЛичный транспорт\n\
/buyhouse /enter /exit /lockhouse\tЖильё\n\
/job /work /endwork\tРабота\n\
/duty /members /911\tФракции\n\
/gps /report\tНавигация и жалоба",
        "Закрыть", "");

    SendClientMessage(playerid, COLOR_GREY, "Подсказка: играйте от лица персонажа, OOC-разговоры — в скобках (( )).");
    return 1;
}

CMD:cmds(playerid, params[])
{
    return cmd_help(playerid, params);
}

// --- Ролевой чат ------------------------------------------------------------

CMD:me(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsage(playerid, "/me [действие]");
    }
    return Chat_Me(playerid, params);
}

CMD:do(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsage(playerid, "/do [описание обстановки]");
    }
    return Chat_Do(playerid, params);
}

CMD:try(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsage(playerid, "/try [действие] — успех определяет случай");
    }
    return Chat_TryAction(playerid, params);
}

CMD:s(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsage(playerid, "/s [текст] — крик");
    }
    return Chat_Shout(playerid, params);
}

CMD:l(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsage(playerid, "/l [текст] — сказать тихо");
    }
    return Chat_Low(playerid, params);
}

CMD:w(playerid, params[])
{
    new token[16], text[144];
    if (!GetParamStr(params, 0, token, sizeof(token)) || !GetParamRest(params, 1, text, sizeof(text)))
    {
        return SendUsage(playerid, "/w [id/ник] [текст]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    if (!IsPlayerNearPlayer(playerid, targetid, CHAT_RANGE_WHISPER))
    {
        return SendError(playerid, "Слишком далеко, чтобы шептать.");
    }
    return Chat_Whisper(playerid, targetid, text);
}

CMD:b(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsage(playerid, "/b [текст] — OOC для тех, кто рядом");
    }
    return Chat_LocalOOC(playerid, params);
}

CMD:o(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsage(playerid, "/o [текст] — OOC для всего сервера");
    }
    if (gPlayer[playerid][pLevel] < 2)
    {
        return SendError(playerid, "Глобальный OOC доступен со 2 уровня.");
    }
    return Chat_GlobalOOC(playerid, params);
}

CMD:ooc(playerid, params[])
{
    return cmd_o(playerid, params);
}

CMD:pm(playerid, params[])
{
    new token[16], text[144];
    if (!GetParamStr(params, 0, token, sizeof(token)) || !GetParamRest(params, 1, text, sizeof(text)))
    {
        return SendUsage(playerid, "/pm [id/ник] [текст]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    if (targetid == playerid)
    {
        return SendError(playerid, "Сами себе писать не нужно.");
    }
    return Chat_PM(playerid, targetid, text);
}

CMD:r(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsage(playerid, "/r [текст] — рация фракции");
    }
    return Chat_Radio(playerid, params);
}

CMD:m(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsage(playerid, "/m [текст] — громкоговоритель");
    }
    if (gPlayer[playerid][pFaction] == FACTION_NONE || !gPlayer[playerid][pDuty])
    {
        return SendError(playerid, "Громкоговоритель есть только у служб на дежурстве.");
    }
    return Chat_Megaphone(playerid, params);
}

// --- Информация -------------------------------------------------------------

CMD:stats(playerid, params[])
{
    #pragma unused params
    return HUD_ShowStats(playerid, playerid);
}

CMD:id(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsage(playerid, "/id [часть ника]");
    }

    new text[160], count = 0;
    SendClientMessage(playerid, COLOR_GREY, "--- Результаты поиска ---");

    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (!IsPlayerConnected(i) || !gPlayer[i][pLogged])
        {
            continue;
        }
        if (strfind(gPlayer[i][pName], params, true) == -1)
        {
            continue;
        }
        format(text, sizeof(text), "  [%d] %s", i, gPlayer[i][pName]);
        SendClientMessage(playerid, COLOR_WHITE, text);
        count++;
    }

    if (count == 0)
    {
        SendClientMessage(playerid, COLOR_GREY, "  Ничего не найдено.");
    }
    return 1;
}

CMD:time(playerid, params[])
{
    #pragma unused params

    new hour, minute, second, year, month, day, text[96];
    gettime(hour, minute, second);
    getdate(year, month, day);

    format(text, sizeof(text), "Сейчас %02d:%02d:%02d, %02d.%02d.%d", hour, minute, second, day, month, year);
    return SendInfo(playerid, text);
}

CMD:gps(playerid, params[])
{
    #pragma unused params

    new text[128];
    SendClientMessage(playerid, COLOR_BLUE, "--- Точки на карте ---");

    format(text, sizeof(text), "  Банк и мэрия: %.0f, %.0f", BANK_X, BANK_Y);
    SendClientMessage(playerid, COLOR_WHITE, text);
    format(text, sizeof(text), "  Автосалон: %.0f, %.0f", DEALERSHIP_X, DEALERSHIP_Y);
    SendClientMessage(playerid, COLOR_WHITE, text);
    format(text, sizeof(text), "  Центр занятости: %.0f, %.0f", JOBCENTER_X, JOBCENTER_Y);
    SendClientMessage(playerid, COLOR_WHITE, text);
    format(text, sizeof(text), "  Больница: %.0f, %.0f", HOSPITAL_X, HOSPITAL_Y);
    SendClientMessage(playerid, COLOR_WHITE, text);
    format(text, sizeof(text), "  Участок полиции: %.0f, %.0f", PD_X, PD_Y);
    SendClientMessage(playerid, COLOR_WHITE, text);
    return 1;
}

CMD:report(playerid, params[])
{
    if (isnull(params))
    {
        return SendUsage(playerid, "/report [что случилось]");
    }

    new text[224];
    format(text, sizeof(text), "[Жалоба] %s (%d): %s", GetName(playerid), playerid, params);
    SendAdminMessage(ADMIN_MODERATOR, COLOR_YELLOW, text);
    Database_Log("report", text);

    return SendSuccess(playerid, "Жалоба отправлена администрации.");
}

// --- Деньги -----------------------------------------------------------------

CMD:bank(playerid, params[])
{
    #pragma unused params

    if (!IsPlayerInRangeOfPoint(playerid, 8.0, BANK_X, BANK_Y, BANK_Z))
    {
        return SendError(playerid, "Подойдите к банку. Где он — подскажет /gps.");
    }
    return Money_ShowBankMenu(playerid);
}

CMD:atm(playerid, params[])
{
    return cmd_bank(playerid, params);
}

CMD:givecash(playerid, params[])
{
    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 2)
    {
        return SendUsage(playerid, "/givecash [id/ник] [сумма]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    if (targetid == playerid)
    {
        return SendError(playerid, "Себе передать нельзя.");
    }
    return Money_HandCash(playerid, targetid, GetParamInt(params, 1, 0));
}

CMD:pay(playerid, params[])
{
    return cmd_givecash(playerid, params);
}

// --- Телефон ----------------------------------------------------------------

CMD:buyphone(playerid, params[])
{
    #pragma unused params
    return Phone_Buy(playerid);
}

CMD:number(playerid, params[])
{
    #pragma unused params

    if (gPlayer[playerid][pPhone] == 0)
    {
        return SendError(playerid, "У вас нет телефона. Купить: /buyphone");
    }

    new text[96];
    format(text, sizeof(text), "Ваш номер: %d", gPlayer[playerid][pPhone]);
    return SendInfo(playerid, text);
}

CMD:call(playerid, params[])
{
    new number = GetParamInt(params, 0, 0);
    if (number <= 0)
    {
        return SendUsage(playerid, "/call [номер]");
    }
    return Phone_Call(playerid, number);
}

CMD:pickup(playerid, params[])
{
    #pragma unused params
    return Phone_Pickup(playerid);
}

CMD:hangup(playerid, params[])
{
    #pragma unused params
    return Phone_Hangup(playerid);
}

CMD:h(playerid, params[])
{
    return cmd_hangup(playerid, params);
}

CMD:sms(playerid, params[])
{
    new text[144];
    new number = GetParamInt(params, 0, 0);

    if (number <= 0 || !GetParamRest(params, 1, text, sizeof(text)))
    {
        return SendUsage(playerid, "/sms [номер] [текст]");
    }
    return Phone_SMS(playerid, number, text);
}

// --- Транспорт --------------------------------------------------------------

CMD:buycar(playerid, params[])
{
    #pragma unused params

    if (!IsPlayerInRangeOfPoint(playerid, 12.0, DEALERSHIP_X, DEALERSHIP_Y, DEALERSHIP_Z))
    {
        return SendError(playerid, "Автосалон находится в другом месте — смотрите /gps.");
    }
    return Vehicle_ShowDealer(playerid);
}

CMD:mycars(playerid, params[])
{
    #pragma unused params
    return Vehicle_ShowOwned(playerid);
}

CMD:lock(playerid, params[])
{
    #pragma unused params
    return Vehicle_ToggleLock(playerid);
}

CMD:park(playerid, params[])
{
    #pragma unused params
    return Vehicle_Park(playerid);
}

CMD:engine(playerid, params[])
{
    #pragma unused params

    if (!IsPlayerDriver(playerid))
    {
        return SendError(playerid, "Нужно сидеть за рулём.");
    }

    new vehicleid = GetPlayerVehicleID(playerid);
    new engine, lights, alarm, doors, bonnet, boot, objective;
    GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);

    engine = (engine == 1) ? 0 : 1;
    SetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);

    new text[128];
    format(text, sizeof(text), "* %s %s двигатель.", GetRPName(playerid),
        (engine == 1) ? "заводит" : "глушит");
    return SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, text);
}

CMD:sellcar(playerid, params[])
{
    new index = GetParamInt(params, 0, -1);
    if (index < 1)
    {
        return SendUsage(playerid, "/sellcar [номер в списке /mycars]");
    }

    new slot = Vehicle_SlotByListIndex(playerid, index - 1);
    if (slot == -1)
    {
        return SendError(playerid, "Такой машины у вас нет.");
    }
    return Vehicle_Sell(playerid, slot);
}

// --- Жильё ------------------------------------------------------------------

CMD:buyhouse(playerid, params[])
{
    #pragma unused params
    return House_Buy(playerid);
}

CMD:sellhouse(playerid, params[])
{
    #pragma unused params
    return House_Sell(playerid);
}

CMD:enter(playerid, params[])
{
    #pragma unused params
    return House_Enter(playerid);
}

CMD:exit(playerid, params[])
{
    #pragma unused params
    return House_Exit(playerid);
}

CMD:lockhouse(playerid, params[])
{
    #pragma unused params
    return House_ToggleLock(playerid);
}

// --- Работа -----------------------------------------------------------------

CMD:job(playerid, params[])
{
    #pragma unused params

    if (!IsPlayerInRangeOfPoint(playerid, 10.0, JOBCENTER_X, JOBCENTER_Y, JOBCENTER_Z))
    {
        return SendError(playerid, "Центр занятости находится в другом месте — смотрите /gps.");
    }
    return Job_ShowList(playerid);
}

CMD:work(playerid, params[])
{
    #pragma unused params
    return Job_Start(playerid);
}

CMD:endwork(playerid, params[])
{
    #pragma unused params
    return Job_End(playerid);
}

CMD:quitjob(playerid, params[])
{
    #pragma unused params
    return Job_Set(playerid, JOB_NONE);
}

CMD:fare(playerid, params[])
{
    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 2)
    {
        return SendUsage(playerid, "/fare [id/ник] [сумма]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Пассажир не найден.");
    }
    return Job_TaxiFare(playerid, targetid, GetParamInt(params, 1, 0));
}

CMD:repair(playerid, params[])
{
    #pragma unused params
    return Job_Repair(playerid);
}

// --- Фракции ----------------------------------------------------------------

CMD:duty(playerid, params[])
{
    #pragma unused params
    return Faction_ToggleDuty(playerid);
}

CMD:members(playerid, params[])
{
    #pragma unused params

    if (gPlayer[playerid][pFaction] == FACTION_NONE)
    {
        return SendError(playerid, "Вы не состоите во фракции.");
    }
    return Faction_ShowMembers(playerid, gPlayer[playerid][pFaction]);
}

CMD:cuff(playerid, params[])
{
    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)))
    {
        return SendUsage(playerid, "/cuff [id/ник]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    return Faction_Cuff(playerid, targetid);
}

CMD:uncuff(playerid, params[])
{
    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)))
    {
        return SendUsage(playerid, "/uncuff [id/ник]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    return Faction_Uncuff(playerid, targetid);
}

CMD:arrest(playerid, params[])
{
    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)))
    {
        return SendUsage(playerid, "/arrest [id/ник]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    return Faction_Arrest(playerid, targetid);
}

CMD:ticket(playerid, params[])
{
    new token[16], reason[96];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 3
        || !GetParamRest(params, 2, reason, sizeof(reason)))
    {
        return SendUsage(playerid, "/ticket [id/ник] [сумма] [причина]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    return Faction_Ticket(playerid, targetid, GetParamInt(params, 1, 0), reason);
}

CMD:su(playerid, params[])
{
    new token[16], reason[96];
    if (!GetParamStr(params, 0, token, sizeof(token)) || CountParams(params) < 3
        || !GetParamRest(params, 2, reason, sizeof(reason)))
    {
        return SendUsage(playerid, "/su [id/ник] [уровень розыска 1-6] [причина]");
    }
    if (!Faction_IsCop(playerid))
    {
        return SendError(playerid, "Только полицейский на дежурстве может это сделать.");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }

    new level = GetParamInt(params, 1, 0);
    if (level < 1 || level > 6)
    {
        return SendError(playerid, "Уровень розыска: от 1 до 6.");
    }

    Faction_SetWanted(targetid, level);

    new text[224];
    format(text, sizeof(text), "[Розыск] %s объявлен в розыск (%d). Причина: %s",
        GetRPName(targetid), level, reason);
    SendFactionMessage(FACTION_POLICE, COLOR_POLICE, text);
    SendClientMessage(targetid, COLOR_RED, text);
    return 1;
}

CMD:clearwanted(playerid, params[])
{
    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)))
    {
        return SendUsage(playerid, "/clearwanted [id/ник]");
    }
    if (!Faction_IsCop(playerid))
    {
        return SendError(playerid, "Только полицейский на дежурстве может это сделать.");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }

    Faction_SetWanted(targetid, 0);
    SendInfo(targetid, "С вас сняли розыск.");
    return SendSuccess(playerid, "Розыск снят.");
}

CMD:heal(playerid, params[])
{
    new token[16];
    if (!GetParamStr(params, 0, token, sizeof(token)))
    {
        return SendUsage(playerid, "/heal [id/ник]");
    }

    new targetid = FindPlayer(token);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Игрок не найден.");
    }
    return Faction_Heal(playerid, targetid);
}

CMD:911(playerid, params[])
{
    new service[16], text[144];
    if (!GetParamStr(params, 0, service, sizeof(service)) || !GetParamRest(params, 1, text, sizeof(text)))
    {
        return SendUsage(playerid, "/911 [police/medic] [сообщение]");
    }
    if (gPlayer[playerid][pPhone] == 0)
    {
        return SendError(playerid, "Нужен телефон. Купить: /buyphone");
    }

    new faction = FACTION_NONE;
    if (strcmp(service, "police", true) == 0 || strcmp(service, "полиция", true) == 0)
    {
        faction = FACTION_POLICE;
    }
    else if (strcmp(service, "medic", true) == 0 || strcmp(service, "медик", true) == 0)
    {
        faction = FACTION_MEDIC;
    }
    else
    {
        return SendError(playerid, "Служба: police или medic.");
    }

    new Float:x, Float:y, Float:z, message[256];
    GetPlayerPos(playerid, x, y, z);

    format(message, sizeof(message), "[911 -> %s] %s (номер %d): %s | Координаты: %.0f, %.0f",
        gFaction[faction][fName], GetRPName(playerid), gPlayer[playerid][pPhone], text, x, y);
    SendFactionMessage(faction, gFaction[faction][fColour], message);

    return SendSuccess(playerid, "Вызов принят диспетчером.");
}

// --- Прочее -----------------------------------------------------------------

CMD:accept(playerid, params[])
{
    new what[16];
    if (!GetParamStr(params, 0, what, sizeof(what)))
    {
        return SendUsage(playerid, "/accept death — согласиться на госпитализацию");
    }
    if (strcmp(what, "death", true) != 0)
    {
        return SendError(playerid, "Доступно: /accept death");
    }
    if (!gPlayer[playerid][pInjured])
    {
        return SendError(playerid, "Вы не ранены.");
    }
    return Death_ToHospital(playerid);
}
