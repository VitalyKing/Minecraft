/*
    Фракции: дежурство, полицейские и медицинские действия, розыск.
*/

#if defined _rp_factions_included
    #endinput
#endif
#define _rp_factions_included

stock bool:Faction_IsCop(playerid)
{
    return (gPlayer[playerid][pFaction] == FACTION_POLICE && gPlayer[playerid][pDuty]);
}

stock bool:Faction_IsMedic(playerid)
{
    return (gPlayer[playerid][pFaction] == FACTION_MEDIC && gPlayer[playerid][pDuty]);
}

stock Faction_ToggleDuty(playerid)
{
    if (gPlayer[playerid][pFaction] == FACTION_NONE)
    {
        return SendError(playerid, "Вы не состоите во фракции.");
    }

    gPlayer[playerid][pDuty] = !gPlayer[playerid][pDuty];

    new text[160];
    if (gPlayer[playerid][pDuty])
    {
        SetPlayerColor(playerid, gFaction[gPlayer[playerid][pFaction]][fColour]);
        SetPlayerArmour(playerid, (gPlayer[playerid][pFaction] == FACTION_POLICE) ? 100.0 : 0.0);

        format(text, sizeof(text), "* %s заступает на службу (%s).",
            GetRPName(playerid), gFaction[gPlayer[playerid][pFaction]][fName]);
    }
    else
    {
        SetPlayerColor(playerid, COLOR_WHITE);
        format(text, sizeof(text), "* %s уходит со службы.", GetRPName(playerid));
    }

    SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, text);
    return 1;
}

stock Faction_SetWanted(playerid, level)
{
    if (level < 0)
    {
        level = 0;
    }
    if (level > 6)
    {
        level = 6;
    }

    gPlayer[playerid][pWanted] = level;
    SetPlayerWantedLevel(playerid, level);
    Account_Save(playerid);
    return 1;
}

stock Faction_Cuff(playerid, targetid)
{
    if (!Faction_IsCop(playerid))
    {
        return SendError(playerid, "Только полицейский на дежурстве может это сделать.");
    }
    if (!IsPlayerNearPlayer(playerid, targetid, 4.0))
    {
        return SendError(playerid, "Подозреваемый должен быть рядом.");
    }
    if (gPlayer[targetid][pCuffed])
    {
        return SendError(playerid, "Он уже в наручниках. Снять: /uncuff");
    }

    gPlayer[targetid][pCuffed] = true;
    gPlayer[targetid][pCuffedBy] = playerid;

    SetPlayerSpecialAction(targetid, SPECIAL_ACTION_CUFFED);
    TogglePlayerControllable(targetid, false);

    new text[160];
    format(text, sizeof(text), "* %s надевает наручники на %s.", GetRPName(playerid), GetRPName(targetid));
    SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, text);

    SendInfo(targetid, "На вас надели наручники. Вы не можете двигаться.");
    return 1;
}

stock Faction_Uncuff(playerid, targetid)
{
    if (!Faction_IsCop(playerid))
    {
        return SendError(playerid, "Только полицейский на дежурстве может это сделать.");
    }
    if (!IsPlayerNearPlayer(playerid, targetid, 4.0))
    {
        return SendError(playerid, "Подозреваемый должен быть рядом.");
    }
    if (!gPlayer[targetid][pCuffed])
    {
        return SendError(playerid, "Он не в наручниках.");
    }

    gPlayer[targetid][pCuffed] = false;
    gPlayer[targetid][pCuffedBy] = INVALID_PLAYER_ID;

    SetPlayerSpecialAction(targetid, SPECIAL_ACTION_NONE);
    TogglePlayerControllable(targetid, true);

    new text[160];
    format(text, sizeof(text), "* %s снимает наручники с %s.", GetRPName(playerid), GetRPName(targetid));
    SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, text);
    return 1;
}

stock Faction_Arrest(playerid, targetid)
{
    if (!Faction_IsCop(playerid))
    {
        return SendError(playerid, "Только полицейский на дежурстве может это сделать.");
    }
    if (!IsPlayerNearPlayer(playerid, targetid, 5.0))
    {
        return SendError(playerid, "Подозреваемый должен быть рядом.");
    }
    if (gPlayer[targetid][pWanted] <= 0)
    {
        return SendError(playerid, "У него нет уровня розыска.");
    }

    new minutes = gPlayer[targetid][pWanted] * 2;
    new fine    = gPlayer[targetid][pWanted] * 500;
    new reward  = fine / 2;

    Jail_Put(targetid, minutes * 60);

    if (gPlayer[targetid][pMoney] >= fine)
    {
        GivePlayerCash(targetid, -fine);
    }
    else
    {
        gPlayer[targetid][pBank] -= fine;
    }

    Faction_SetWanted(targetid, 0);
    GivePlayerCash(playerid, reward);
    GiveExperience(playerid, 1);

    new text[192], sum[24];
    FormatMoney(fine, sum, sizeof(sum));
    format(text, sizeof(text), "* %s задерживает %s и увозит в участок.", GetRPName(playerid), GetRPName(targetid));
    SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, text);

    format(text, sizeof(text), "Вы арестованы на %d минут. Штраф: %s", minutes, sum);
    SendClientMessage(targetid, COLOR_RED, text);

    format(text, sizeof(text), "%s арестовал %s на %d мин", GetName(playerid), GetName(targetid), minutes);
    Database_Log("police", text);

    Account_Save(playerid);
    Account_Save(targetid);
    return 1;
}

stock Faction_Ticket(playerid, targetid, amount, const reason[])
{
    if (!Faction_IsCop(playerid))
    {
        return SendError(playerid, "Только полицейский на дежурстве может это сделать.");
    }
    if (!IsPlayerNearPlayer(playerid, targetid, 6.0))
    {
        return SendError(playerid, "Нарушитель должен быть рядом.");
    }
    if (amount <= 0 || amount > 25000)
    {
        return SendError(playerid, "Сумма штрафа: от 1 до 25000.");
    }
    if (gPlayer[targetid][pMoney] < amount)
    {
        return SendError(playerid, "У нарушителя нет такой суммы наличными.");
    }

    GivePlayerCash(targetid, -amount);
    GivePlayerCash(playerid, amount / 4);

    new text[224], sum[24];
    FormatMoney(amount, sum, sizeof(sum));

    format(text, sizeof(text), "%s выписал вам штраф %s. Причина: %s", GetRPName(playerid), sum, reason);
    SendClientMessage(targetid, COLOR_YELLOW, text);

    format(text, sizeof(text), "Штраф %s выписан игроку %s.", sum, GetRPName(targetid));
    SendSuccess(playerid, text);

    Account_Save(playerid);
    Account_Save(targetid);
    return 1;
}

stock Faction_Heal(playerid, targetid)
{
    if (!Faction_IsMedic(playerid))
    {
        return SendError(playerid, "Только медик на дежурстве может это сделать.");
    }
    if (!IsPlayerNearPlayer(playerid, targetid, 4.0))
    {
        return SendError(playerid, "Пациент должен быть рядом.");
    }

    SetPlayerHealth(targetid, 100.0);
    if (gPlayer[targetid][pInjured])
    {
        Death_Revive(targetid);
    }
    GivePlayerCash(playerid, 300);
    GiveExperience(playerid, 1);

    new text[160];
    format(text, sizeof(text), "* %s оказывает первую помощь %s.", GetRPName(playerid), GetRPName(targetid));
    SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, text);

    SendInfo(targetid, "Медик поставил вас на ноги.");
    Account_Save(playerid);
    return 1;
}

stock Faction_Invite(playerid, targetid, faction, rank)
{
    if (faction < 0 || faction > FACTION_MAX)
    {
        return SendError(playerid, "Неверный номер фракции.");
    }
    if (rank < 0 || rank > 5)
    {
        return SendError(playerid, "Ранг: от 0 до 5.");
    }

    gPlayer[targetid][pFaction] = faction;
    gPlayer[targetid][pRank] = rank;
    gPlayer[targetid][pDuty] = false;
    SetPlayerColor(targetid, COLOR_WHITE);
    Account_Save(targetid);

    new text[192];
    format(text, sizeof(text), "Вас приняли во фракцию «%s», ранг: %s.",
        gFaction[faction][fName], gFactionRank[faction][rank]);
    SendClientMessage(targetid, gFaction[faction][fColour], text);

    format(text, sizeof(text), "%s теперь во фракции «%s» (%s).",
        GetRPName(targetid), gFaction[faction][fName], gFactionRank[faction][rank]);
    SendSuccess(playerid, text);

    format(text, sizeof(text), "%s выдал %s фракцию %d ранг %d",
        GetName(playerid), GetName(targetid), faction, rank);
    Database_Log("faction", text);
    return 1;
}

stock Faction_ShowMembers(playerid, faction)
{
    new text[160], count = 0;

    format(text, sizeof(text), "--- %s: сотрудники в сети ---", gFaction[faction][fName]);
    SendClientMessage(playerid, gFaction[faction][fColour], text);

    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (!IsPlayerConnected(i) || !gPlayer[i][pLogged] || gPlayer[i][pFaction] != faction)
        {
            continue;
        }
        format(text, sizeof(text), "  %s %s (%d) — %s",
            gFactionRank[faction][gPlayer[i][pRank]], GetRPName(i), i,
            gPlayer[i][pDuty] ? "на службе" : "не на службе");
        SendClientMessage(playerid, COLOR_WHITE, text);
        count++;
    }

    if (count == 0)
    {
        SendClientMessage(playerid, COLOR_GREY, "  Никого нет в сети.");
    }
    return 1;
}

// --- Тюрьма -----------------------------------------------------------------

stock Jail_Put(playerid, seconds)
{
    gPlayer[playerid][pJailTime] = seconds;

    SetPlayerInterior(playerid, 10);
    SetPlayerVirtualWorld(playerid, JAIL_CELL_WORLD);
    SetPlayerPos(playerid, JAIL_X, JAIL_Y, JAIL_Z);
    ResetPlayerWeapons(playerid);

    gPlayer[playerid][pCuffed] = false;
    gPlayer[playerid][pCuffedBy] = INVALID_PLAYER_ID;
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
    TogglePlayerControllable(playerid, true);

    Account_Save(playerid);
    return 1;
}

stock Jail_Release(playerid)
{
    gPlayer[playerid][pJailTime] = 0;

    SetPlayerInterior(playerid, 0);
    SetPlayerVirtualWorld(playerid, 0);
    SetPlayerPos(playerid, PD_X, PD_Y, PD_Z);

    SendInfo(playerid, "Вы отбыли срок и вышли на свободу.");
    Account_Save(playerid);
    return 1;
}
