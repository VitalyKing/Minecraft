/*
    Интерфейс: статус игрока и спидометр на игровых текстдравах.
*/

#if defined _rp_hud_included
    #endinput
#endif
#define _rp_hud_included

new PlayerText:gHudStatus[MAX_PLAYERS];
new PlayerText:gHudSpeed[MAX_PLAYERS];
new bool:gHudCreated[MAX_PLAYERS];

stock HUD_Create(playerid)
{
    if (gHudCreated[playerid])
    {
        return 0;
    }

    gHudStatus[playerid] = CreatePlayerTextDraw(playerid, 500.0, 106.0, "_");
    PlayerTextDrawFont(playerid, gHudStatus[playerid], TEXT_DRAW_FONT_2);
    PlayerTextDrawLetterSize(playerid, gHudStatus[playerid], 0.22, 1.1);
    PlayerTextDrawColour(playerid, gHudStatus[playerid], 0xFFFFFFFF);
    PlayerTextDrawSetShadow(playerid, gHudStatus[playerid], 0);
    PlayerTextDrawSetOutline(playerid, gHudStatus[playerid], 1);
    PlayerTextDrawBackgroundColour(playerid, gHudStatus[playerid], 0x00000099);
    PlayerTextDrawAlignment(playerid, gHudStatus[playerid], TEXT_DRAW_ALIGN_LEFT);
    PlayerTextDrawSetProportional(playerid, gHudStatus[playerid], true);

    gHudSpeed[playerid] = CreatePlayerTextDraw(playerid, 500.0, 380.0, "_");
    PlayerTextDrawFont(playerid, gHudSpeed[playerid], TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(playerid, gHudSpeed[playerid], 0.30, 1.4);
    PlayerTextDrawColour(playerid, gHudSpeed[playerid], 0xF2C14EFF);
    PlayerTextDrawSetShadow(playerid, gHudSpeed[playerid], 0);
    PlayerTextDrawSetOutline(playerid, gHudSpeed[playerid], 1);
    PlayerTextDrawBackgroundColour(playerid, gHudSpeed[playerid], 0x00000099);
    PlayerTextDrawAlignment(playerid, gHudSpeed[playerid], TEXT_DRAW_ALIGN_LEFT);
    PlayerTextDrawSetProportional(playerid, gHudSpeed[playerid], true);

    gHudCreated[playerid] = true;
    return 1;
}

stock HUD_Destroy(playerid)
{
    if (!gHudCreated[playerid])
    {
        return 0;
    }

    PlayerTextDrawDestroy(playerid, gHudStatus[playerid]);
    PlayerTextDrawDestroy(playerid, gHudSpeed[playerid]);
    gHudCreated[playerid] = false;
    return 1;
}

stock HUD_Show(playerid)
{
    HUD_Create(playerid);
    HUD_Update(playerid);
    PlayerTextDrawShow(playerid, gHudStatus[playerid]);
    return 1;
}

stock HUD_Hide(playerid)
{
    if (!gHudCreated[playerid])
    {
        return 0;
    }
    PlayerTextDrawHide(playerid, gHudStatus[playerid]);
    PlayerTextDrawHide(playerid, gHudSpeed[playerid]);
    return 1;
}

stock HUD_Update(playerid)
{
    if (!gHudCreated[playerid] || !gPlayer[playerid][pLogged])
    {
        return 0;
    }

    new text[192], cash[24], bank[24], hour, minute, second;
    gettime(hour, minute, second);

    FormatMoney(gPlayer[playerid][pMoney], cash, sizeof(cash));
    FormatMoney(gPlayer[playerid][pBank], bank, sizeof(bank));

    format(text, sizeof(text), "~w~%s~n~~g~%s~n~~w~~h~~h~%s~n~~y~lvl %d  ~w~%02d:%02d",
        gPlayer[playerid][pName], cash, bank, gPlayer[playerid][pLevel], hour, minute);

    PlayerTextDrawSetString(playerid, gHudStatus[playerid], text);
    return 1;
}

stock HUD_UpdateSpeed(playerid)
{
    if (!gHudCreated[playerid] || !gPlayer[playerid][pLogged])
    {
        return 0;
    }

    if (!IsPlayerInAnyVehicle(playerid))
    {
        PlayerTextDrawHide(playerid, gHudSpeed[playerid]);
        return 0;
    }

    new vehicleid = GetPlayerVehicleID(playerid);
    new Float:health;
    GetVehicleHealth(vehicleid, health);

    new text[128], name[24];
    GetVehicleDisplayName(GetVehicleModel(vehicleid), name, sizeof(name));

    format(text, sizeof(text), "~y~%s~n~~w~%d km/h~n~~r~HP %d",
        name, floatround(GetVehicleSpeed(vehicleid)), floatround(health / 10.0));

    PlayerTextDrawSetString(playerid, gHudSpeed[playerid], text);
    PlayerTextDrawShow(playerid, gHudSpeed[playerid]);
    return 1;
}

stock HUD_ShowStats(playerid, targetid)
{
    new body[900], cash[24], bank[24], playtime[32];

    FormatMoney(gPlayer[targetid][pMoney], cash, sizeof(cash));
    FormatMoney(gPlayer[targetid][pBank], bank, sizeof(bank));
    FormatDuration(gPlayer[targetid][pPlaytime] * 60, playtime, sizeof(playtime));

    new houses = 0;
    for (new i = 0; i < gHouseCount; i++)
    {
        if (gHouse[i][hOwnerID] == gPlayer[targetid][pSQLID])
        {
            houses++;
        }
    }

    format(body, sizeof(body),
        "{FFFFFF}Имя:\t{F2C14E}%s{FFFFFF}\n\
Уровень:\t%d  ({AFAFAF}%d/%d опыта{FFFFFF})\n\
Наличные:\t{63C46A}%s{FFFFFF}\n\
В банке:\t{63C46A}%s{FFFFFF}\n\
Фракция:\t%s (%s)\n\
Работа:\t%s\n\
Телефон:\t%d\n\
Розыск:\t%d\n\
Домов:\t%d\n\
Машин:\t%d\n\
В игре:\t%s\n\
Статус:\t%s",
        gPlayer[targetid][pName],
        gPlayer[targetid][pLevel], gPlayer[targetid][pExp], EXP_PER_LEVEL * gPlayer[targetid][pLevel],
        cash, bank,
        gFaction[gPlayer[targetid][pFaction]][fName],
        gFactionRank[gPlayer[targetid][pFaction]][gPlayer[targetid][pRank]],
        gJobName[gPlayer[targetid][pJob]],
        gPlayer[targetid][pPhone],
        gPlayer[targetid][pWanted],
        houses,
        Vehicle_CountOwned(gPlayer[targetid][pSQLID]),
        playtime,
        gAdminRank[gPlayer[targetid][pAdmin]]);

    ShowPlayerDialog(playerid, DIALOG_STATS, DIALOG_STYLE_TABLIST, "Досье персонажа", body, "Закрыть", "");
    return 1;
}
