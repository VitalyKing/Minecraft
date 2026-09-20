/*
    Телефон: покупка номера, звонки, SMS.
*/

#if defined _rp_phone_included
    #endinput
#endif
#define _rp_phone_included

stock Phone_FindByNumber(number)
{
    if (number <= 0)
    {
        return INVALID_PLAYER_ID;
    }
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i) && gPlayer[i][pLogged] && gPlayer[i][pPhone] == number)
        {
            return i;
        }
    }
    return INVALID_PLAYER_ID;
}

stock bool:Phone_NumberTaken(number)
{
    new query[128], bool:taken = false;
    format(query, sizeof(query), "SELECT id FROM accounts WHERE phone = %d LIMIT 1;", number);

    new DBResult:result = RP_DB_Query(gDB, query);
    if (_:result != 0)
    {
        taken = (RP_DB_RowCount(result) > 0);
        RP_DB_Free(result);
    }
    return taken;
}

stock Phone_Buy(playerid)
{
    if (gPlayer[playerid][pPhone] != 0)
    {
        new text[96];
        format(text, sizeof(text), "У вас уже есть номер: %d", gPlayer[playerid][pPhone]);
        return SendError(playerid, text);
    }
    if (gPlayer[playerid][pMoney] < PHONE_PRICE)
    {
        return SendError(playerid, "Не хватает наличных на телефон.");
    }

    new number = 0;
    for (new attempt = 0; attempt < 50; attempt++)
    {
        new candidate = 100000 + random(899999);
        if (!Phone_NumberTaken(candidate))
        {
            number = candidate;
            break;
        }
    }
    if (number == 0)
    {
        return SendError(playerid, "Свободные номера закончились, попробуйте позже.");
    }

    GivePlayerCash(playerid, -PHONE_PRICE);
    gPlayer[playerid][pPhone] = number;
    Account_Save(playerid);

    new text[128];
    format(text, sizeof(text), "Телефон куплен. Ваш номер: {F2C14E}%d{FFFFFF}. Звонок: /call [номер]", number);
    SendClientMessage(playerid, COLOR_WHITE, text);
    return 1;
}

stock Phone_Call(playerid, number)
{
    if (gPlayer[playerid][pPhone] == 0)
    {
        return SendError(playerid, "У вас нет телефона. Купить: /buyphone");
    }
    if (gPlayer[playerid][pCallPartner] != INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Вы уже разговариваете. Положить трубку: /hangup");
    }

    new targetid = Phone_FindByNumber(number);
    if (targetid == INVALID_PLAYER_ID)
    {
        SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, "* Абонент недоступен.");
        return SendError(playerid, "Абонент недоступен.");
    }
    if (targetid == playerid)
    {
        return SendError(playerid, "Нельзя звонить самому себе.");
    }
    if (gPlayer[targetid][pCallPartner] != INVALID_PLAYER_ID || gPlayer[targetid][pCallRinging])
    {
        SendError(playerid, "Занято.");
        return 1;
    }

    gPlayer[playerid][pCallPartner] = targetid;
    gPlayer[playerid][pCallRinging] = true;
    gPlayer[targetid][pCallPartner] = playerid;
    gPlayer[targetid][pCallRinging] = true;

    new text[160];
    format(text, sizeof(text), "* Телефон %s звонит.", GetRPName(targetid));
    SendNearbyMessage(targetid, COLOR_ME, CHAT_RANGE_ACTION, text);

    format(text, sizeof(text), "Входящий звонок с номера %d. Ответить: /pickup, сбросить: /hangup",
        gPlayer[playerid][pPhone]);
    SendClientMessage(targetid, COLOR_YELLOW, text);

    SendInfo(playerid, "Идут гудки... Положить трубку: /hangup");
    return 1;
}

stock Phone_Pickup(playerid)
{
    new partner = gPlayer[playerid][pCallPartner];
    if (partner == INVALID_PLAYER_ID || !gPlayer[playerid][pCallRinging])
    {
        return SendError(playerid, "Вам никто не звонит.");
    }

    gPlayer[playerid][pCallRinging] = false;
    gPlayer[partner][pCallRinging] = false;
    gPlayer[playerid][pCallSeconds] = 0;
    gPlayer[partner][pCallSeconds] = 0;

    new text[160];
    format(text, sizeof(text), "* %s берёт трубку.", GetRPName(playerid));
    SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, text);

    SendInfo(playerid, "Соединение установлено. Говорите обычным чатом.");
    SendInfo(partner, "Вам ответили. Говорите обычным чатом.");
    return 1;
}

stock Phone_Hangup(playerid)
{
    new partner = gPlayer[playerid][pCallPartner];
    if (partner == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Вы не разговариваете по телефону.");
    }

    gPlayer[playerid][pCallPartner] = INVALID_PLAYER_ID;
    gPlayer[playerid][pCallRinging] = false;
    gPlayer[playerid][pCallSeconds] = 0;

    if (IsPlayerConnected(partner))
    {
        gPlayer[partner][pCallPartner] = INVALID_PLAYER_ID;
        gPlayer[partner][pCallRinging] = false;
        gPlayer[partner][pCallSeconds] = 0;
        SendInfo(partner, "Собеседник положил трубку.");
    }

    new text[128];
    format(text, sizeof(text), "* %s кладёт трубку.", GetRPName(playerid));
    SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, text);
    return 1;
}

// Речь, которая уходит собеседнику по телефону.
stock Phone_RelaySpeech(playerid, const text[])
{
    new partner = gPlayer[playerid][pCallPartner];
    if (partner == INVALID_PLAYER_ID || gPlayer[playerid][pCallRinging])
    {
        return 0;
    }

    new message[224];
    format(message, sizeof(message), "(телефон) %s говорит: %s", GetRPName(playerid), text);
    SendClientMessage(partner, COLOR_LIGHTBLUE, message);
    return 1;
}

stock Phone_SMS(playerid, number, const text[])
{
    if (gPlayer[playerid][pPhone] == 0)
    {
        return SendError(playerid, "У вас нет телефона.");
    }
    if (gPlayer[playerid][pMoney] < SMS_COST)
    {
        return SendError(playerid, "Не хватает денег на SMS.");
    }

    new targetid = Phone_FindByNumber(number);
    if (targetid == INVALID_PLAYER_ID)
    {
        return SendError(playerid, "Сообщение не доставлено: абонент недоступен.");
    }

    GivePlayerCash(playerid, -SMS_COST);

    new message[224];
    format(message, sizeof(message), "SMS от %d: %s", gPlayer[playerid][pPhone], text);
    SendClientMessage(targetid, COLOR_LIGHTGREEN, message);

    format(message, sizeof(message), "SMS для %d отправлено.", number);
    SendSuccess(playerid, message);

    format(message, sizeof(message), "* Телефон %s коротко пиликает.", GetRPName(targetid));
    SendNearbyMessage(targetid, COLOR_ME, CHAT_RANGE_ACTION, message);
    return 1;
}

// Посекундная тарификация, вызывается из секундного таймера.
stock Phone_Tick(playerid)
{
    new partner = gPlayer[playerid][pCallPartner];
    if (partner == INVALID_PLAYER_ID || gPlayer[playerid][pCallRinging])
    {
        return 0;
    }
    if (!IsPlayerConnected(partner))
    {
        Phone_Hangup(playerid);
        return 0;
    }

    gPlayer[playerid][pCallSeconds]++;
    if (gPlayer[playerid][pCallSeconds] % 60 == 0)
    {
        if (gPlayer[playerid][pMoney] < CALL_COST_PER_MIN)
        {
            SendInfo(playerid, "Баланс телефона исчерпан, звонок прерван.");
            Phone_Hangup(playerid);
            return 0;
        }
        GivePlayerCash(playerid, -CALL_COST_PER_MIN);
    }
    return 1;
}
