/*
    Глобальное состояние игрового режима.
*/

#if defined _rp_vars_included
    #endinput
#endif
#define _rp_vars_included

new DB:gDB = DB:0;

new gPlayer[MAX_PLAYERS][E_PLAYER];

new gHouse[MAX_HOUSES][E_HOUSE];
new gHouseCount = 0;

new gOwnedVehicle[MAX_OWNED_VEHICLES][E_VEHICLE];
new gOwnedVehicleCount = 0;

// vehicleid -> индекс в gOwnedVehicle, -1 если машина не приватная
new gVehicleSlot[MAX_VEHICLES];

new const gFaction[FACTION_MAX + 1][E_FACTION_INFO] =
{
    {"Гражданский",     "",      COLOR_WHITE,  COLOR_WHITE,  0},
    {"LSPD",            "Офицер", COLOR_POLICE, COLOR_POLICE, 900},
    {"Больница",        "Медик",  COLOR_MEDIC,  COLOR_MEDIC,  800},
    {"Мэрия",           "Клерк",  COLOR_GOV,    COLOR_GOV,    750},
    {"Новости",         "Репортёр", COLOR_NEWS, COLOR_NEWS,   600}
};

new const gFactionRank[FACTION_MAX + 1][6][24] =
{
    {"Гражданский", "", "", "", "", ""},
    {"Кадет", "Офицер", "Сержант", "Лейтенант", "Капитан", "Шеф полиции"},
    {"Стажёр", "Санитар", "Фельдшер", "Врач", "Хирург", "Главврач"},
    {"Практикант", "Клерк", "Советник", "Секретарь", "Зам. мэра", "Мэр"},
    {"Стажёр", "Корреспондент", "Репортёр", "Ведущий", "Редактор", "Главред"}
};

new const gJobName[JOB_MAX + 1][24] =
{
    "Безработный",
    "Курьер",
    "Таксист",
    "Механик"
};

new const gAdminRank[6][20] =
{
    "Игрок",
    "Модератор",
    "Администратор",
    "Ст. администратор",
    "Гл. администратор",
    "Владелец"
};

new const gSpawnSkins[8] =
{
    26, 29, 17, 98, 134, 178, 192, 211
};

new const gDealerCar[][E_DEALER_CAR] =
{
    {400, "Landstalker",  38000},
    {401, "Bravura",      16000},
    {404, "Perennial",    14000},
    {410, "Manana",       12000},
    {412, "Voodoo",       30000},
    {418, "Moonbeam",     19000},
    {419, "Esperanto",    17000},
    {426, "Premier",      34000},
    {445, "Admiral",      36000},
    {466, "Glendale",     13000},
    {475, "Sabre",        41000},
    {489, "Rancher",      44000},
    {492, "Greenwood",    15000},
    {496, "Blista Compact", 27000},
    {507, "Elegant",      33000},
    {516, "Nebula",       18000},
    {518, "Buccaneer",    22000},
    {526, "Fortune",      24000},
    {540, "Vincent",      26000},
    {547, "Primo",        21000},
    {560, "Sultan",       78000},
    {562, "Elegy",        82000},
    {565, "Flash",        69000},
    {566, "Tahoma",       25000},
    {580, "Stafford",     47000},
    {585, "Emperor",      23000},
    {600, "Picador",      16000},
    {603, "Phoenix",      61000}
};

// Маршрут курьера: точки доставки по Лос-Сантосу.
new const Float:gCourierRoute[][3] =
{
    {1176.1147, -1323.0475, 14.0016},
    {1352.3639, -1758.6011, 13.5078},
    {2103.5486, -1806.4288, 13.5547},
    {2483.1748, -1959.1750, 13.5469},
    {2352.3901, -1357.4302, 24.0000},
    {1929.3900, -1770.3800, 13.5469},
    {1481.0521, -1770.5177, 18.7958},
    {1352.9000, -1160.5000, 24.0400},
    {1024.8600, -1029.7900, 32.1016},
    {785.3000,  -1370.4400, 13.5290}
};
