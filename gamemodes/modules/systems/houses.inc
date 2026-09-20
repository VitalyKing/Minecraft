/*
    Дома: покупка, вход/выход, замок, продажа.
    Интерьеры берутся стандартные из SA-MP, стримеры не нужны.
*/

#if defined _rp_houses_included
    #endinput
#endif
#define _rp_houses_included

// Интерьеры: id, координаты внутри.
static const Float:gHouseInterior[][4] =
{
    {1.0, 223.0410, 1289.1720, 1082.1406},
    {2.0, 225.6300, 1240.0000, 1082.1406},
    {3.0, 235.5080, 1189.1700, 1080.2578},
    {5.0, 226.2830, 1114.2100, 1080.9922},
    {6.0, 227.0740, 1114.2000, 1080.9922},
    {9.0, 24.3800,  1341.5900, 1084.3750},
    {10.0, 5.2460,  1344.6700, 1084.3750},
    {11.0, 22.5910, 1404.2200, 1084.4297}
};

stock House_Rebuild(index)
{
    if (index < 0 || index >= gHouseCount)
    {
        return 0;
    }

    if (gHouse[index][hPickup] != 0)
    {
        DestroyPickup(gHouse[index][hPickup]);
        gHouse[index][hPickup] = 0;
    }
    if (gHouse[index][hLabel] != Text3D:INVALID_3DTEXT_ID)
    {
        Delete3DTextLabel(gHouse[index][hLabel]);
        gHouse[index][hLabel] = Text3D:INVALID_3DTEXT_ID;
    }

    new label[256], price[24];
    FormatMoney(gHouse[index][hPrice], price, sizeof(price));

    if (gHouse[index][hOwnerID] == 0)
    {
        format(label, sizeof(label),
            "{63C46A}Дом #%d{FFFFFF}\n%s\nЦена: {F2C14E}%s{FFFFFF}\n{AFAFAF}/buyhouse",
            gHouse[index][hSQLID], gHouse[index][hDescription], price);
        gHouse[index][hPickup] = CreatePickup(1273, 23,
            gHouse[index][hEntranceX], gHouse[index][hEntranceY], gHouse[index][hEntranceZ], 0);
    }
    else
    {
        format(label, sizeof(label),
            "{5B9BD5}Дом #%d{FFFFFF}\n%s\nВладелец: {F2C14E}%s{FFFFFF}\nДверь: %s",
            gHouse[index][hSQLID], gHouse[index][hDescription], gHouse[index][hOwnerName],
            gHouse[index][hLocked] ? "{E04C4C}заперта" : "{63C46A}открыта");
        gHouse[index][hPickup] = CreatePickup(1272, 23,
            gHouse[index][hEntranceX], gHouse[index][hEntranceY], gHouse[index][hEntranceZ], 0);
    }

    gHouse[index][hLabel] = Create3DTextLabel(label, COLOR_WHITE,
        gHouse[index][hEntranceX], gHouse[index][hEntranceY], gHouse[index][hEntranceZ] + 0.4,
        18.0, 0, true);
    return 1;
}

stock House_LoadAll()
{
    gHouseCount = 0;

    new DBResult:result = RP_DB_Query(gDB,
        "SELECT h.*, a.name AS owner_name FROM houses h LEFT JOIN accounts a ON a.id = h.owner_id ORDER BY h.id;");

    if (_:result == 0)
    {
        return 0;
    }

    new rows = RP_DB_RowCount(result);
    for (new i = 0; i < rows && gHouseCount < MAX_HOUSES; i++)
    {
        new index = gHouseCount;

        gHouse[index][hSQLID]     = RP_DB_FieldInt(result, "id");
        gHouse[index][hOwnerID]   = RP_DB_FieldInt(result, "owner_id");
        gHouse[index][hPrice]     = RP_DB_FieldInt(result, "price");
        gHouse[index][hEntranceX] = RP_DB_FieldFloat(result, "ex");
        gHouse[index][hEntranceY] = RP_DB_FieldFloat(result, "ey");
        gHouse[index][hEntranceZ] = RP_DB_FieldFloat(result, "ez");
        gHouse[index][hExitX]     = RP_DB_FieldFloat(result, "ix");
        gHouse[index][hExitY]     = RP_DB_FieldFloat(result, "iy");
        gHouse[index][hExitZ]     = RP_DB_FieldFloat(result, "iz");
        gHouse[index][hInterior]  = RP_DB_FieldInt(result, "interior");
        gHouse[index][hLocked]    = (RP_DB_FieldInt(result, "locked") != 0);
        RP_DB_FieldString(result, "description", gHouse[index][hDescription], 64);
        RP_DB_FieldString(result, "owner_name", gHouse[index][hOwnerName], MAX_PLAYER_NAME + 1);

        gHouse[index][hLabel] = Text3D:INVALID_3DTEXT_ID;
        gHouse[index][hPickup] = 0;

        gHouseCount++;
        House_Rebuild(index);

        if (!RP_DB_NextRow(result))
        {
            break;
        }
    }

    RP_DB_Free(result);

    new line[96];
    format(line, sizeof(line), "[Дома] Загружено: %d", gHouseCount);
    print(line);
    return gHouseCount;
}

stock House_Save(index)
{
    if (index < 0 || index >= gHouseCount)
    {
        return 0;
    }

    new safeDescription[160], query[480];
    DB_Escape(gHouse[index][hDescription], safeDescription, sizeof(safeDescription));

    format(query, sizeof(query),
        "UPDATE houses SET owner_id = %d, price = %d, ex = %f, ey = %f, ez = %f, ix = %f, iy = %f, iz = %f, \
        interior = %d, locked = %d, description = '%s' WHERE id = %d;",
        gHouse[index][hOwnerID], gHouse[index][hPrice],
        gHouse[index][hEntranceX], gHouse[index][hEntranceY], gHouse[index][hEntranceZ],
        gHouse[index][hExitX], gHouse[index][hExitY], gHouse[index][hExitZ],
        gHouse[index][hInterior], gHouse[index][hLocked] ? 1 : 0,
        safeDescription, gHouse[index][hSQLID]);

    Database_Exec(query);
    return 1;
}

stock House_Create(playerid, price, const description[])
{
    if (gHouseCount >= MAX_HOUSES)
    {
        return SendError(playerid, "Достигнут лимит домов.");
    }

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    new pick = random(sizeof(gHouseInterior));
    new safeDescription[160], query[480];
    DB_Escape(description, safeDescription, sizeof(safeDescription));

    format(query, sizeof(query),
        "INSERT INTO houses (owner_id, price, ex, ey, ez, ix, iy, iz, interior, locked, description) \
        VALUES (0, %d, %f, %f, %f, %f, %f, %f, %d, 1, '%s');",
        price, x, y, z,
        gHouseInterior[pick][1], gHouseInterior[pick][2], gHouseInterior[pick][3],
        floatround(gHouseInterior[pick][0]), safeDescription);
    Database_Exec(query);

    new index = gHouseCount++;
    gHouse[index][hSQLID]     = Database_LastInsertID();
    gHouse[index][hOwnerID]   = 0;
    gHouse[index][hPrice]     = price;
    gHouse[index][hEntranceX] = x;
    gHouse[index][hEntranceY] = y;
    gHouse[index][hEntranceZ] = z;
    gHouse[index][hExitX]     = gHouseInterior[pick][1];
    gHouse[index][hExitY]     = gHouseInterior[pick][2];
    gHouse[index][hExitZ]     = gHouseInterior[pick][3];
    gHouse[index][hInterior]  = floatround(gHouseInterior[pick][0]);
    gHouse[index][hLocked]    = true;
    gHouse[index][hLabel]     = Text3D:INVALID_3DTEXT_ID;
    gHouse[index][hPickup]    = 0;
    format(gHouse[index][hOwnerName], MAX_PLAYER_NAME + 1, "%s", "");
    format(gHouse[index][hDescription], 64, "%s", description);

    House_Rebuild(index);

    new text[128];
    format(text, sizeof(text), "Дом #%d создан здесь. Интерьер %d.", gHouse[index][hSQLID], gHouse[index][hInterior]);
    SendSuccess(playerid, text);
    return 1;
}

// Ближайший дом ко входу, -1 если далеко.
stock House_NearestEntrance(playerid, Float:range = 3.0)
{
    if (GetPlayerVirtualWorld(playerid) != 0 || GetPlayerInterior(playerid) != 0)
    {
        return -1;                                    // вход ищем только на улице
    }

    new best = -1;
    new Float:bestDistance = range;

    for (new i = 0; i < gHouseCount; i++)
    {
        new Float:distance = GetPlayerDistanceFromPoint(playerid,
            gHouse[i][hEntranceX], gHouse[i][hEntranceY], gHouse[i][hEntranceZ]);
        if (distance < bestDistance)
        {
            bestDistance = distance;
            best = i;
        }
    }
    return best;
}

stock House_IndexBySQLID(sqlid)
{
    for (new i = 0; i < gHouseCount; i++)
    {
        if (gHouse[i][hSQLID] == sqlid)
        {
            return i;
        }
    }
    return -1;
}

stock House_Buy(playerid)
{
    new index = House_NearestEntrance(playerid);
    if (index == -1)
    {
        return SendError(playerid, "Рядом нет дома на продажу.");
    }
    if (gHouse[index][hOwnerID] != 0)
    {
        return SendError(playerid, "У этого дома уже есть владелец.");
    }
    for (new i = 0; i < gHouseCount; i++)
    {
        if (gHouse[i][hOwnerID] == gPlayer[playerid][pSQLID])
        {
            return SendError(playerid, "Нельзя владеть двумя домами. Сначала /sellhouse.");
        }
    }
    if (gPlayer[playerid][pMoney] < gHouse[index][hPrice])
    {
        new text[128], need[24];
        FormatMoney(gHouse[index][hPrice] - gPlayer[playerid][pMoney], need, sizeof(need));
        format(text, sizeof(text), "Не хватает %s наличными.", need);
        return SendError(playerid, text);
    }

    GivePlayerCash(playerid, -gHouse[index][hPrice]);
    gHouse[index][hOwnerID] = gPlayer[playerid][pSQLID];
    gHouse[index][hLocked]  = true;
    format(gHouse[index][hOwnerName], MAX_PLAYER_NAME + 1, "%s", gPlayer[playerid][pName]);

    House_Save(index);
    House_Rebuild(index);
    Account_Save(playerid);

    new text[160], sum[24];
    FormatMoney(gHouse[index][hPrice], sum, sizeof(sum));
    format(text, sizeof(text), "Поздравляем с покупкой дома #%d за %s! Вход: /enter", gHouse[index][hSQLID], sum);
    SendSuccess(playerid, text);

    format(text, sizeof(text), "%s купил дом #%d за %s", GetName(playerid), gHouse[index][hSQLID], sum);
    Database_Log("house", text);
    return 1;
}

stock House_Sell(playerid)
{
    for (new i = 0; i < gHouseCount; i++)
    {
        if (gHouse[i][hOwnerID] != gPlayer[playerid][pSQLID])
        {
            continue;
        }

        new refund = (gHouse[i][hPrice] * 70) / 100;
        gHouse[i][hOwnerID] = 0;
        gHouse[i][hLocked]  = true;
        format(gHouse[i][hOwnerName], MAX_PLAYER_NAME + 1, "%s", "");

        House_Save(i);
        House_Rebuild(i);

        GivePlayerCash(playerid, refund);
        Account_Save(playerid);

        new text[128], sum[24];
        FormatMoney(refund, sum, sizeof(sum));
        format(text, sizeof(text), "Дом #%d продан государству за %s.", gHouse[i][hSQLID], sum);
        return SendSuccess(playerid, text);
    }
    return SendError(playerid, "У вас нет дома.");
}

stock House_Enter(playerid)
{
    new index = House_NearestEntrance(playerid);
    if (index == -1)
    {
        return SendError(playerid, "Рядом нет двери.");
    }
    if (gHouse[index][hLocked] && gHouse[index][hOwnerID] != gPlayer[playerid][pSQLID])
    {
        SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, "* Дверь заперта.");
        return SendError(playerid, "Дверь заперта.");
    }

    SetPlayerPos(playerid, gHouse[index][hExitX], gHouse[index][hExitY], gHouse[index][hExitZ]);
    SetPlayerInterior(playerid, gHouse[index][hInterior]);
    SetPlayerVirtualWorld(playerid, 1000 + gHouse[index][hSQLID]);
    gPlayer[playerid][pInHouse] = index;

    SendInfo(playerid, "Вы вошли в дом. Выход: /exit");
    return 1;
}

stock House_Exit(playerid)
{
    new index = gPlayer[playerid][pInHouse];
    if (index < 0 || index >= gHouseCount)
    {
        return SendError(playerid, "Вы не в доме.");
    }

    SetPlayerPos(playerid, gHouse[index][hEntranceX], gHouse[index][hEntranceY], gHouse[index][hEntranceZ]);
    SetPlayerInterior(playerid, 0);
    SetPlayerVirtualWorld(playerid, 0);
    gPlayer[playerid][pInHouse] = -1;
    return 1;
}

stock House_ToggleLock(playerid)
{
    new index = -1;

    if (gPlayer[playerid][pInHouse] != -1)
    {
        index = gPlayer[playerid][pInHouse];
    }
    else
    {
        index = House_NearestEntrance(playerid, 5.0);
    }

    if (index == -1)
    {
        return SendError(playerid, "Рядом нет вашего дома.");
    }
    if (gHouse[index][hOwnerID] != gPlayer[playerid][pSQLID])
    {
        return SendError(playerid, "Это не ваш дом.");
    }

    gHouse[index][hLocked] = !gHouse[index][hLocked];
    House_Save(index);
    House_Rebuild(index);

    new text[96];
    format(text, sizeof(text), "* %s %s дверь.", GetRPName(playerid),
        gHouse[index][hLocked] ? "запирает" : "отпирает");
    SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, text);
    return 1;
}
