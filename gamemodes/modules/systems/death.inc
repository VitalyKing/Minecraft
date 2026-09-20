/*
    Смерть и тяжёлое ранение: игрок не умирает мгновенно,
    а лежит и ждёт медика. Через INJURED_SECONDS его забирает больница.
*/

#if defined _rp_death_included
    #endinput
#endif
#define _rp_death_included

stock Death_Wound(playerid)
{
    gPlayer[playerid][pInjured] = true;
    gPlayer[playerid][pInjuredTime] = INJURED_SECONDS;

    gPlayer[playerid][pCuffed] = false;
    gPlayer[playerid][pCuffedBy] = INVALID_PLAYER_ID;

    if (gPlayer[playerid][pCallPartner] != INVALID_PLAYER_ID)
    {
        Phone_Hangup(playerid);
    }

    new text[192];
    format(text, sizeof(text), "* %s теряет сознание и падает на землю.", GetRPName(playerid));
    SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, text);

    SendClientMessage(playerid, COLOR_RED, "Вы тяжело ранены. Ждите медика или наберите /accept death, чтобы очнуться в больнице.");

    format(text, sizeof(text), "[Вызов 911] %s тяжело ранен, требуется медик.", GetRPName(playerid));
    SendFactionMessage(FACTION_MEDIC, COLOR_MEDIC, text);
    return 1;
}

stock Death_Revive(playerid)
{
    gPlayer[playerid][pInjured] = false;
    gPlayer[playerid][pInjuredTime] = 0;

    SetPlayerHealth(playerid, 60.0);
    TogglePlayerControllable(playerid, true);
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
    return 1;
}

stock Death_ToHospital(playerid)
{
    gPlayer[playerid][pInjured] = false;
    gPlayer[playerid][pInjuredTime] = 0;

    new fee = HOSPITAL_FEE;
    if (gPlayer[playerid][pMoney] >= fee)
    {
        GivePlayerCash(playerid, -fee);
    }
    else
    {
        gPlayer[playerid][pBank] -= fee;
    }

    gPlayer[playerid][pPosX] = HOSPITAL_X;
    gPlayer[playerid][pPosY] = HOSPITAL_Y;
    gPlayer[playerid][pPosZ] = HOSPITAL_Z;
    gPlayer[playerid][pPosA] = HOSPITAL_A;
    gPlayer[playerid][pInterior] = 0;
    gPlayer[playerid][pWorld] = 0;

    SetPlayerInterior(playerid, 0);
    SetPlayerVirtualWorld(playerid, 0);
    SetPlayerPos(playerid, HOSPITAL_X, HOSPITAL_Y, HOSPITAL_Z);
    SetPlayerFacingAngle(playerid, HOSPITAL_A);
    SetPlayerHealth(playerid, 50.0);
    SetPlayerArmour(playerid, 0.0);
    ResetPlayerWeapons(playerid);
    TogglePlayerControllable(playerid, true);
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

    new text[160], sum[24];
    FormatMoney(fee, sum, sizeof(sum));
    format(text, sizeof(text), "Вы очнулись в больнице Всех Святых. Счёт за лечение: %s", sum);
    SendClientMessage(playerid, COLOR_WHITE, text);

    Account_Save(playerid);
    return 1;
}

// Секундный тик для раненых и заключённых.
stock Death_Tick(playerid)
{
    if (gPlayer[playerid][pInjured])
    {
        gPlayer[playerid][pInjuredTime]--;

        if (gPlayer[playerid][pInjuredTime] <= 0)
        {
            Death_ToHospital(playerid);
        }
        else if (gPlayer[playerid][pInjuredTime] % 30 == 0)
        {
            new text[128];
            format(text, sizeof(text), "Вы истекаете кровью. До приезда скорой: %d сек.", gPlayer[playerid][pInjuredTime]);
            SendClientMessage(playerid, COLOR_RED, text);
        }
    }

    if (gPlayer[playerid][pJailTime] > 0)
    {
        gPlayer[playerid][pJailTime]--;
        if (gPlayer[playerid][pJailTime] <= 0)
        {
            Jail_Release(playerid);
        }
    }

    if (gPlayer[playerid][pMuted] > 0)
    {
        gPlayer[playerid][pMuted]--;
        if (gPlayer[playerid][pMuted] == 0)
        {
            SendInfo(playerid, "Срок мута истёк, вы снова можете писать в чат.");
        }
    }
    return 1;
}
