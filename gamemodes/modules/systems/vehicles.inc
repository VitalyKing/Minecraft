/*
    Личный транспорт: автосалон, покупка, продажа, парковка, сохранение.
*/

#if defined _rp_vehicles_included
    #endinput
#endif
#define _rp_vehicles_included

stock Vehicle_ResetSlots()
{
    for (new i = 0; i < MAX_VEHICLES; i++)
    {
        gVehicleSlot[i] = -1;
    }
    return 1;
}

stock Vehicle_GetSlot(vehicleid)
{
    if (vehicleid < 0 || vehicleid >= MAX_VEHICLES)
    {
        return -1;
    }
    return gVehicleSlot[vehicleid];
}

stock Vehicle_Spawn(slot)
{
    if (slot < 0 || slot >= gOwnedVehicleCount)
    {
        return INVALID_VEHICLE_ID;
    }

    new vehicleid = CreateVehicle(
        gOwnedVehicle[slot][vModel],
        gOwnedVehicle[slot][vSpawnX], gOwnedVehicle[slot][vSpawnY],
        gOwnedVehicle[slot][vSpawnZ], gOwnedVehicle[slot][vSpawnA],
        gOwnedVehicle[slot][vColour1], gOwnedVehicle[slot][vColour2], -1);

    if (vehicleid == INVALID_VEHICLE_ID)
    {
        return INVALID_VEHICLE_ID;
    }

    gOwnedVehicle[slot][vWorldID] = vehicleid;
    if (vehicleid >= 0 && vehicleid < MAX_VEHICLES)
    {
        gVehicleSlot[vehicleid] = slot;
    }

    SetVehicleHealth(vehicleid, gOwnedVehicle[slot][vHealth]);
    SetVehicleParamsEx(vehicleid, 0, 0, 0, gOwnedVehicle[slot][vLocked] ? 1 : 0, 0, 0, 0);

    new plate[16];
    format(plate, sizeof(plate), "LS %04d", gOwnedVehicle[slot][vSQLID] % 10000);
    SetVehicleNumberPlate(vehicleid, plate);

    return vehicleid;
}

stock Vehicle_LoadAll()
{
    gOwnedVehicleCount = 0;

    new DBResult:result = RP_DB_Query(gDB,
        "SELECT v.*, a.name AS owner_name FROM vehicles v LEFT JOIN accounts a ON a.id = v.owner_id ORDER BY v.id;");

    if (_:result == 0)
    {
        return 0;
    }

    new rows = RP_DB_RowCount(result);
    for (new i = 0; i < rows && gOwnedVehicleCount < MAX_OWNED_VEHICLES; i++)
    {
        new slot = gOwnedVehicleCount;

        gOwnedVehicle[slot][vSQLID]   = RP_DB_FieldInt(result, "id");
        gOwnedVehicle[slot][vOwnerID] = RP_DB_FieldInt(result, "owner_id");
        gOwnedVehicle[slot][vModel]   = RP_DB_FieldInt(result, "model");
        gOwnedVehicle[slot][vSpawnX]  = RP_DB_FieldFloat(result, "x");
        gOwnedVehicle[slot][vSpawnY]  = RP_DB_FieldFloat(result, "y");
        gOwnedVehicle[slot][vSpawnZ]  = RP_DB_FieldFloat(result, "z");
        gOwnedVehicle[slot][vSpawnA]  = RP_DB_FieldFloat(result, "a");
        gOwnedVehicle[slot][vColour1] = RP_DB_FieldInt(result, "colour1");
        gOwnedVehicle[slot][vColour2] = RP_DB_FieldInt(result, "colour2");
        gOwnedVehicle[slot][vLocked]  = (RP_DB_FieldInt(result, "locked") != 0);
        gOwnedVehicle[slot][vHealth]  = RP_DB_FieldFloat(result, "health");
        RP_DB_FieldString(result, "owner_name", gOwnedVehicle[slot][vOwnerName], MAX_PLAYER_NAME + 1);

        if (gOwnedVehicle[slot][vHealth] < 250.0)
        {
            gOwnedVehicle[slot][vHealth] = 1000.0;
        }

        gOwnedVehicleCount++;
        Vehicle_Spawn(slot);

        if (!RP_DB_NextRow(result))
        {
            break;
        }
    }

    RP_DB_Free(result);

    new line[96];
    format(line, sizeof(line), "[Транспорт] Загружено личных машин: %d", gOwnedVehicleCount);
    print(line);
    return gOwnedVehicleCount;
}

stock Vehicle_Save(slot)
{
    if (slot < 0 || slot >= gOwnedVehicleCount)
    {
        return 0;
    }

    new query[320];
    format(query, sizeof(query),
        "UPDATE vehicles SET model = %d, x = %f, y = %f, z = %f, a = %f, colour1 = %d, colour2 = %d, \
        locked = %d, health = %f WHERE id = %d;",
        gOwnedVehicle[slot][vModel],
        gOwnedVehicle[slot][vSpawnX], gOwnedVehicle[slot][vSpawnY],
        gOwnedVehicle[slot][vSpawnZ], gOwnedVehicle[slot][vSpawnA],
        gOwnedVehicle[slot][vColour1], gOwnedVehicle[slot][vColour2],
        gOwnedVehicle[slot][vLocked] ? 1 : 0,
        gOwnedVehicle[slot][vHealth],
        gOwnedVehicle[slot][vSQLID]);

    Database_Exec(query);
    return 1;
}

stock Vehicle_SaveAll()
{
    for (new slot = 0; slot < gOwnedVehicleCount; slot++)
    {
        new vehicleid = gOwnedVehicle[slot][vWorldID];
        if (vehicleid != INVALID_VEHICLE_ID)
        {
            new Float:health;
            GetVehicleHealth(vehicleid, health);
            gOwnedVehicle[slot][vHealth] = health;
        }
        Vehicle_Save(slot);
    }
    return 1;
}

stock Vehicle_CountOwned(accountID)
{
    new count = 0;
    for (new slot = 0; slot < gOwnedVehicleCount; slot++)
    {
        if (gOwnedVehicle[slot][vOwnerID] == accountID)
        {
            count++;
        }
    }
    return count;
}

stock Vehicle_LoadForPlayer(playerid)
{
    new count = Vehicle_CountOwned(gPlayer[playerid][pSQLID]);
    if (count > 0)
    {
        new line[96];
        format(line, sizeof(line), "У вас %d личных ТС. Список: /mycars", count);
        SendInfo(playerid, line);
    }
    return count;
}

stock Vehicle_ShowDealer(playerid)
{
    new body[1400], line[80], price[24];
    body[0] = EOS;

    for (new i = 0; i < sizeof(gDealerCar); i++)
    {
        FormatMoney(gDealerCar[i][dPrice], price, sizeof(price));
        format(line, sizeof(line), "%s\t%s\n", gDealerCar[i][dName], price);
        strcat(body, line);
    }

    ShowPlayerDialog(playerid, DIALOG_BUYCAR, DIALOG_STYLE_TABLIST,
        "Автосалон Лос-Сантоса", body, "Купить", "Выход");
    return 1;
}

stock Vehicle_Buy(playerid, dealerIndex)
{
    if (dealerIndex < 0 || dealerIndex >= sizeof(gDealerCar))
    {
        return 0;
    }
    if (gOwnedVehicleCount >= MAX_OWNED_VEHICLES)
    {
        return SendError(playerid, "В городе закончились свободные номера. Обратитесь к администрации.");
    }
    if (Vehicle_CountOwned(gPlayer[playerid][pSQLID]) >= MAX_VEHICLES_PER_PLAYER)
    {
        new text[96];
        format(text, sizeof(text), "Больше %d машин на одного человека не регистрируют.", MAX_VEHICLES_PER_PLAYER);
        return SendError(playerid, text);
    }

    new cost = gDealerCar[dealerIndex][dPrice];
    if (gPlayer[playerid][pMoney] < cost)
    {
        new text[128], need[24];
        FormatMoney(cost - gPlayer[playerid][pMoney], need, sizeof(need));
        format(text, sizeof(text), "Не хватает %s наличными.", need);
        return SendError(playerid, text);
    }

    new Float:x = DEALERSHIP_X + 6.0 + float(random(10)),
        Float:y = DEALERSHIP_Y - 10.0 - float(random(6)),
        Float:z = DEALERSHIP_Z;

    new colour1 = random(126), colour2 = random(126);

    new query[320];
    format(query, sizeof(query),
        "INSERT INTO vehicles (owner_id, model, x, y, z, a, colour1, colour2, locked, health) \
        VALUES (%d, %d, %f, %f, %f, %f, %d, %d, 1, 1000.0);",
        gPlayer[playerid][pSQLID], gDealerCar[dealerIndex][dModel], x, y, z, 0.0,
        colour1, colour2);
    Database_Exec(query);

    new slot = gOwnedVehicleCount++;
    gOwnedVehicle[slot][vSQLID]   = Database_LastInsertID();
    gOwnedVehicle[slot][vOwnerID] = gPlayer[playerid][pSQLID];
    gOwnedVehicle[slot][vModel]   = gDealerCar[dealerIndex][dModel];
    gOwnedVehicle[slot][vSpawnX]  = x;
    gOwnedVehicle[slot][vSpawnY]  = y;
    gOwnedVehicle[slot][vSpawnZ]  = z;
    gOwnedVehicle[slot][vSpawnA]  = 0.0;
    gOwnedVehicle[slot][vColour1] = colour1;
    gOwnedVehicle[slot][vColour2] = colour2;
    gOwnedVehicle[slot][vLocked]  = false;
    gOwnedVehicle[slot][vHealth]  = 1000.0;
    format(gOwnedVehicle[slot][vOwnerName], MAX_PLAYER_NAME + 1, "%s", gPlayer[playerid][pName]);

    Vehicle_Spawn(slot);
    GivePlayerCash(playerid, -cost);
    Account_Save(playerid);

    new text[160], sum[24];
    FormatMoney(cost, sum, sizeof(sum));
    format(text, sizeof(text), "Вы купили %s за %s. Машина ждёт на парковке салона.",
        gDealerCar[dealerIndex][dName], sum);
    SendSuccess(playerid, text);

    format(text, sizeof(text), "%s купил %s за %s", GetName(playerid), gDealerCar[dealerIndex][dName], sum);
    Database_Log("vehicle", text);
    return 1;
}

stock Vehicle_Sell(playerid, slot)
{
    if (slot < 0 || slot >= gOwnedVehicleCount)
    {
        return 0;
    }
    if (gOwnedVehicle[slot][vOwnerID] != gPlayer[playerid][pSQLID])
    {
        return SendError(playerid, "Это не ваша машина.");
    }

    new refund = 0;
    for (new i = 0; i < sizeof(gDealerCar); i++)
    {
        if (gDealerCar[i][dModel] == gOwnedVehicle[slot][vModel])
        {
            refund = (gDealerCar[i][dPrice] * 60) / 100;
            break;
        }
    }
    if (refund == 0)
    {
        refund = 5000;
    }

    new query[96];
    format(query, sizeof(query), "DELETE FROM vehicles WHERE id = %d;", gOwnedVehicle[slot][vSQLID]);
    Database_Exec(query);

    if (gOwnedVehicle[slot][vWorldID] != INVALID_VEHICLE_ID)
    {
        new vehicleid = gOwnedVehicle[slot][vWorldID];
        if (vehicleid >= 0 && vehicleid < MAX_VEHICLES)
        {
            gVehicleSlot[vehicleid] = -1;
        }
        DestroyVehicle(vehicleid);
    }

    // Сдвигаем массив, чтобы не держать дырок.
    for (new i = slot; i < gOwnedVehicleCount - 1; i++)
    {
        gOwnedVehicle[i] = gOwnedVehicle[i + 1];
        new vehicleid = gOwnedVehicle[i][vWorldID];
        if (vehicleid >= 0 && vehicleid < MAX_VEHICLES)
        {
            gVehicleSlot[vehicleid] = i;
        }
    }
    gOwnedVehicleCount--;

    GivePlayerCash(playerid, refund);
    Account_Save(playerid);

    new text[128], sum[24];
    FormatMoney(refund, sum, sizeof(sum));
    format(text, sizeof(text), "Машина продана государству за %s.", sum);
    SendSuccess(playerid, text);
    return 1;
}

stock Vehicle_ShowOwned(playerid)
{
    new body[1200], line[128], count = 0, name[24];
    body[0] = EOS;

    for (new slot = 0; slot < gOwnedVehicleCount; slot++)
    {
        if (gOwnedVehicle[slot][vOwnerID] != gPlayer[playerid][pSQLID])
        {
            continue;
        }
        GetVehicleDisplayName(gOwnedVehicle[slot][vModel], name, sizeof(name));
        format(line, sizeof(line), "%s\t%s\t{AFAFAF}#%d\n",
            name, gOwnedVehicle[slot][vLocked] ? "{E04C4C}закрыта" : "{63C46A}открыта",
            gOwnedVehicle[slot][vSQLID]);
        strcat(body, line);
        count++;
    }

    if (count == 0)
    {
        return SendInfo(playerid, "У вас пока нет личного транспорта. Автосалон: /gps");
    }

    ShowPlayerDialog(playerid, DIALOG_MYCARS, DIALOG_STYLE_TABLIST,
        "Ваш транспорт", body, "Найти", "Закрыть");
    return 1;
}

// Индекс slot по порядковому номеру в списке игрока.
stock Vehicle_SlotByListIndex(playerid, listIndex)
{
    new count = 0;
    for (new slot = 0; slot < gOwnedVehicleCount; slot++)
    {
        if (gOwnedVehicle[slot][vOwnerID] != gPlayer[playerid][pSQLID])
        {
            continue;
        }
        if (count == listIndex)
        {
            return slot;
        }
        count++;
    }
    return -1;
}

stock Vehicle_ToggleLock(playerid)
{
    new best = -1;
    new Float:bestDistance = 6.0;

    for (new slot = 0; slot < gOwnedVehicleCount; slot++)
    {
        if (gOwnedVehicle[slot][vOwnerID] != gPlayer[playerid][pSQLID])
        {
            continue;
        }
        new vehicleid = gOwnedVehicle[slot][vWorldID];
        if (vehicleid == INVALID_VEHICLE_ID)
        {
            continue;
        }

        new Float:x, Float:y, Float:z;
        GetVehiclePos(vehicleid, x, y, z);

        new Float:distance = GetPlayerDistanceFromPoint(playerid, x, y, z);
        if (distance < bestDistance)
        {
            bestDistance = distance;
            best = slot;
        }
    }

    if (best == -1)
    {
        return SendError(playerid, "Рядом нет вашей машины.");
    }

    gOwnedVehicle[best][vLocked] = !gOwnedVehicle[best][vLocked];
    SetVehicleParamsEx(gOwnedVehicle[best][vWorldID], 0, 0, 0, gOwnedVehicle[best][vLocked] ? 1 : 0, 0, 0, 0);
    Vehicle_Save(best);

    new text[96];
    format(text, sizeof(text), "* %s %s свою машину.", GetRPName(playerid),
        gOwnedVehicle[best][vLocked] ? "закрывает" : "открывает");
    SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, text);
    return 1;
}

stock Vehicle_Park(playerid)
{
    if (!IsPlayerDriver(playerid))
    {
        return SendError(playerid, "Нужно сидеть за рулём.");
    }

    new vehicleid = GetPlayerVehicleID(playerid);
    new slot = Vehicle_GetSlot(vehicleid);

    if (slot == -1 || gOwnedVehicle[slot][vOwnerID] != gPlayer[playerid][pSQLID])
    {
        return SendError(playerid, "Это не ваша машина.");
    }

    new Float:x, Float:y, Float:z, Float:a;
    GetVehiclePos(vehicleid, x, y, z);
    GetVehicleZAngle(vehicleid, a);

    gOwnedVehicle[slot][vSpawnX] = x;
    gOwnedVehicle[slot][vSpawnY] = y;
    gOwnedVehicle[slot][vSpawnZ] = z;
    gOwnedVehicle[slot][vSpawnA] = a;

    new Float:health;
    GetVehicleHealth(vehicleid, health);
    gOwnedVehicle[slot][vHealth] = health;

    Vehicle_Save(slot);
    SendSuccess(playerid, "Новое место парковки сохранено.");
    return 1;
}

// Может ли игрок сесть за руль этой машины.
stock bool:Vehicle_CanUse(playerid, vehicleid)
{
    new slot = Vehicle_GetSlot(vehicleid);
    if (slot == -1)
    {
        return true;                                  // городской транспорт
    }
    if (gOwnedVehicle[slot][vOwnerID] == gPlayer[playerid][pSQLID])
    {
        return true;
    }
    return !gOwnedVehicle[slot][vLocked];
}
