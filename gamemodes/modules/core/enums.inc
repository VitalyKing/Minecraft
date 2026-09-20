/*
    Структуры данных игрока, домов, транспорта и фракций.
*/

#if defined _rp_enums_included
    #endinput
#endif
#define _rp_enums_included

enum E_PLAYER
{
    pSQLID,                         // id строки в таблице accounts, 0 = не загружен
    pName[MAX_PLAYER_NAME + 1],
    pIP[16],
    bool:pLogged,
    bool:pRegistering,
    pLoginTries,

    pAdmin,
    pSkin,
    pMoney,
    pBank,
    pLevel,
    pExp,
    pPlaytime,                      // минут всего
    pMinuteTick,                    // накопитель секунд до следующей минуты

    Float:pHealth,
    Float:pArmour,
    Float:pPosX,
    Float:pPosY,
    Float:pPosZ,
    Float:pPosA,
    pInterior,
    pWorld,

    pFaction,
    pRank,
    bool:pDuty,
    pJob,
    pJobStep,                       // текущая точка маршрута работы
    pJobPay,                        // накопленная оплата за смену

    pWanted,
    pJailTime,                      // секунд до освобождения
    pPhone,                         // номер телефона, 0 = нет
    pMuted,                         // секунд мута
    pWarnings,

    bool:pInjured,
    pInjuredTime,

    bool:pCuffed,
    pCuffedBy,

    pCallPartner,                   // playerid собеседника, INVALID_PLAYER_ID если нет
    bool:pCallRinging,              // мы ждём ответа
    pCallSeconds,

    pInHouse,                       // id дома, -1 снаружи
    pLastVehicle,

    bool:pAdminDuty,
    bool:pSpawned,
    bool:pOocMuted,

    pPaydayTick,                    // минут до зарплаты
    pAfkTick,
    pLastMoney,                     // для античита денег
    Float:pLastHealth,
    pSpawnTick,

    pDialogTarget                   // вспомогательное значение между диалогами
}

enum E_HOUSE
{
    hSQLID,
    hOwnerID,                       // 0 = продаётся
    hOwnerName[MAX_PLAYER_NAME + 1],
    hPrice,
    Float:hEntranceX,
    Float:hEntranceY,
    Float:hEntranceZ,
    Float:hExitX,
    Float:hExitY,
    Float:hExitZ,
    hInterior,
    bool:hLocked,
    hDescription[64],
    Text3D:hLabel,
    hPickup
}

enum E_VEHICLE
{
    vSQLID,
    vOwnerID,
    vOwnerName[MAX_PLAYER_NAME + 1],
    vModel,
    Float:vSpawnX,
    Float:vSpawnY,
    Float:vSpawnZ,
    Float:vSpawnA,
    vColour1,
    vColour2,
    bool:vLocked,
    Float:vHealth,
    vWorldID                        // созданный CreateVehicle id, INVALID_VEHICLE_ID если не создан
}

enum E_FACTION_INFO
{
    fName[32],
    fTag[12],
    fColour,
    fRadioColour,
    fSalary
}

enum E_DEALER_CAR
{
    dModel,
    dName[24],
    dPrice
}
