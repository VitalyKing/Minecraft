/*
    Базовая защита: деньги и здоровье живут на сервере,
    клиентские значения только отображают серверные.
*/

#if defined _rp_anticheat_included
    #endinput
#endif
#define _rp_anticheat_included

stock AC_SyncMoney(playerid)
{
    new client = GetPlayerMoney(playerid);
    new server = gPlayer[playerid][pMoney];

    if (client == server)
    {
        return 0;
    }

    // Клиент разошёлся с сервером — возвращаем серверное значение.
    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, server);

    if (client > server + 250)
    {
        new text[160];
        format(text, sizeof(text), "[АЧ] %s (%d): деньги на клиенте %d, на сервере %d",
            gPlayer[playerid][pName], playerid, client, server);
        SendAdminMessage(ADMIN_ADMIN, COLOR_ADMIN, text);
        Database_Log("anticheat", text);
    }
    return 1;
}

stock AC_CheckHealth(playerid)
{
    if (gPlayer[playerid][pAdminDuty] || gPlayer[playerid][pInjured])
    {
        return 0;
    }

    new Float:health;
    GetPlayerHealth(playerid, health);

    // Лечение без источника: скачок вверх более чем на 25 hp за секунду.
    if (health > gPlayer[playerid][pLastHealth] + 25.0 && gPlayer[playerid][pLastHealth] > 0.0)
    {
        new text[160];
        format(text, sizeof(text), "[АЧ] %s (%d): здоровье %.0f -> %.0f за секунду",
            gPlayer[playerid][pName], playerid, gPlayer[playerid][pLastHealth], health);
        SendAdminMessage(ADMIN_ADMIN, COLOR_ADMIN, text);
        Database_Log("anticheat", text);
    }

    gPlayer[playerid][pLastHealth] = health;
    return 1;
}

// Телепорт без причины: расстояние за секунду больше разумного.
stock AC_CheckTeleport(playerid)
{
    if (gPlayer[playerid][pAdminDuty] || !gPlayer[playerid][pSpawned])
    {
        return 0;
    }
    if (GetTickCount() - gPlayer[playerid][pSpawnTick] < 5000)
    {
        return 0;                                     // только что заспавнился
    }

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    new Float:limit = IsPlayerInAnyVehicle(playerid) ? 180.0 : 60.0;
    new Float:moved = VectorSize(x - gPlayer[playerid][pPosX], y - gPlayer[playerid][pPosY], z - gPlayer[playerid][pPosZ]);

    if (moved > limit && gPlayer[playerid][pPosX] != 0.0)
    {
        new text[160];
        format(text, sizeof(text), "[АЧ] %s (%d): переместился на %.0f м за секунду",
            gPlayer[playerid][pName], playerid, moved);
        SendAdminMessage(ADMIN_ADMIN, COLOR_ADMIN, text);
        Database_Log("anticheat", text);
    }

    gPlayer[playerid][pPosX] = x;
    gPlayer[playerid][pPosY] = y;
    gPlayer[playerid][pPosZ] = z;
    return 1;
}
