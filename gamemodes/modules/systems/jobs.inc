/*
    Работы: курьер, таксист, механик.
*/

#if defined _rp_jobs_included
    #endinput
#endif
#define _rp_jobs_included

stock Job_ShowList(playerid)
{
    ShowPlayerDialog(playerid, DIALOG_JOB_LIST, DIALOG_STYLE_TABLIST_HEADERS,
        "Центр занятости",
        "Профессия\tОписание\tОплата\n\
Курьер\tРазвозите посылки по городу\t~$400 за точку\n\
Таксист\tВозите людей за деньги\tпо счётчику\n\
Механик\tЧините машины на дороге\t$250 за ремонт\n\
Уволиться\tВернуться к свободной жизни\t-",
        "Выбрать", "Отмена");
    return 1;
}

stock Job_Set(playerid, job)
{
    if (job < 0 || job > JOB_MAX)
    {
        return 0;
    }

    gPlayer[playerid][pJob] = job;
    gPlayer[playerid][pJobStep] = -1;
    gPlayer[playerid][pJobPay] = 0;
    DisablePlayerCheckpoint(playerid);
    Account_Save(playerid);

    new text[160];
    if (job == JOB_NONE)
    {
        SendInfo(playerid, "Вы уволились. Возвращайтесь, если передумаете.");
    }
    else
    {
        format(text, sizeof(text), "Вы устроились: %s. Начать смену: /work", gJobName[job]);
        SendSuccess(playerid, text);
    }
    return 1;
}

stock Job_Start(playerid)
{
    switch (gPlayer[playerid][pJob])
    {
        case JOB_COURIER:
        {
            if (!IsPlayerDriver(playerid))
            {
                return SendError(playerid, "Сядьте за руль любой машины и повторите /work.");
            }
            gPlayer[playerid][pJobStep] = random(sizeof(gCourierRoute));
            gPlayer[playerid][pJobPay] = 0;
            Job_SetCourierCheckpoint(playerid);
            SendInfo(playerid, "Смена началась. Езжайте к отметке на карте. Закончить: /endwork");
        }
        case JOB_TAXI:
        {
            if (!IsPlayerDriver(playerid))
            {
                return SendError(playerid, "Сядьте в машину и повторите /work.");
            }
            gPlayer[playerid][pJobStep] = 0;
            SendInfo(playerid, "Смена таксиста началась. Пассажиры платят через /fare.");
        }
        case JOB_MECHANIC:
        {
            gPlayer[playerid][pJobStep] = 0;
            SendInfo(playerid, "Смена механика началась. Чинить машины: /repair");
        }
        default:
        {
            return SendError(playerid, "Сначала устройтесь на работу в центре занятости.");
        }
    }
    return 1;
}

stock Job_End(playerid)
{
    if (gPlayer[playerid][pJobStep] == -1)
    {
        return SendError(playerid, "Смена не начата.");
    }

    new earned = gPlayer[playerid][pJobPay];
    gPlayer[playerid][pJobStep] = -1;
    gPlayer[playerid][pJobPay] = 0;
    DisablePlayerCheckpoint(playerid);

    if (earned > 0)
    {
        GivePlayerCash(playerid, earned);
        Account_Save(playerid);
    }

    new text[128], sum[24];
    FormatMoney(earned, sum, sizeof(sum));
    format(text, sizeof(text), "Смена окончена. Заработано: %s", sum);
    SendInfo(playerid, text);
    return 1;
}

stock Job_SetCourierCheckpoint(playerid)
{
    new step = gPlayer[playerid][pJobStep];
    if (step < 0 || step >= sizeof(gCourierRoute))
    {
        return 0;
    }

    SetPlayerCheckpoint(playerid,
        gCourierRoute[step][0], gCourierRoute[step][1], gCourierRoute[step][2], 5.0);
    return 1;
}

stock Job_CourierDelivered(playerid)
{
    new pay = 300 + random(200) + gPlayer[playerid][pLevel] * 10;
    gPlayer[playerid][pJobPay] += pay;
    GiveExperience(playerid, 1);

    new text[128], sum[24];
    FormatMoney(pay, sum, sizeof(sum));
    format(text, sizeof(text), "Посылка доставлена: +%s. Всего за смену: %d", sum, gPlayer[playerid][pJobPay]);
    SendClientMessage(playerid, COLOR_MONEY, text);

    new next = random(sizeof(gCourierRoute));
    if (next == gPlayer[playerid][pJobStep])
    {
        next = (next + 1) % sizeof(gCourierRoute);
    }
    gPlayer[playerid][pJobStep] = next;
    Job_SetCourierCheckpoint(playerid);
    return 1;
}

stock Job_TaxiFare(playerid, targetid, amount)
{
    if (gPlayer[playerid][pJob] != JOB_TAXI || gPlayer[playerid][pJobStep] == -1)
    {
        return SendError(playerid, "Вы не на смене таксиста.");
    }
    if (!IsPlayerNearPlayer(playerid, targetid, 8.0))
    {
        return SendError(playerid, "Пассажир должен быть рядом.");
    }
    if (amount <= 0 || amount > 5000)
    {
        return SendError(playerid, "Сумма: от 1 до 5000.");
    }
    if (gPlayer[targetid][pMoney] < amount)
    {
        return SendError(playerid, "У пассажира нет такой суммы.");
    }

    GivePlayerCash(targetid, -amount);
    gPlayer[playerid][pJobPay] += amount;
    GiveExperience(playerid, 1);

    new text[160], sum[24];
    FormatMoney(amount, sum, sizeof(sum));

    format(text, sizeof(text), "Вы оплатили поездку: %s", sum);
    SendClientMessage(targetid, COLOR_MONEY, text);

    format(text, sizeof(text), "Пассажир оплатил %s. Всего за смену: %d", sum, gPlayer[playerid][pJobPay]);
    SendClientMessage(playerid, COLOR_MONEY, text);

    Account_Save(targetid);
    return 1;
}

stock Job_Repair(playerid)
{
    if (gPlayer[playerid][pJob] != JOB_MECHANIC || gPlayer[playerid][pJobStep] == -1)
    {
        return SendError(playerid, "Вы не на смене механика.");
    }
    if (IsPlayerInAnyVehicle(playerid))
    {
        return SendError(playerid, "Выйдите из машины, чтобы чинить чужую.");
    }

    new Float:x, Float:y, Float:z, best = INVALID_VEHICLE_ID;
    new Float:bestDistance = 5.0;

    for (new vehicleid = 1; vehicleid < MAX_VEHICLES; vehicleid++)
    {
        if (GetVehicleModel(vehicleid) == 0)
        {
            continue;
        }
        GetVehiclePos(vehicleid, x, y, z);
        if (x == 0.0 && y == 0.0 && z == 0.0)
        {
            continue;
        }

        new Float:distance = GetPlayerDistanceFromPoint(playerid, x, y, z);
        if (distance < bestDistance)
        {
            bestDistance = distance;
            best = vehicleid;
        }
    }

    if (best == INVALID_VEHICLE_ID)
    {
        return SendError(playerid, "Рядом нет машины.");
    }

    new Float:health;
    GetVehicleHealth(best, health);
    if (health >= 990.0)
    {
        return SendError(playerid, "Эта машина в порядке.");
    }

    SetVehicleHealth(best, 1000.0);
    RepairVehicle(best);

    new slot = Vehicle_GetSlot(best);
    if (slot != -1)
    {
        gOwnedVehicle[slot][vHealth] = 1000.0;
        Vehicle_Save(slot);
    }

    gPlayer[playerid][pJobPay] += 250;
    GiveExperience(playerid, 1);

    new text[160];
    format(text, sizeof(text), "* %s чинит машину.", GetRPName(playerid));
    SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, text);

    format(text, sizeof(text), "Ремонт выполнен: +$250. Всего за смену: %d", gPlayer[playerid][pJobPay]);
    SendClientMessage(playerid, COLOR_MONEY, text);
    return 1;
}
