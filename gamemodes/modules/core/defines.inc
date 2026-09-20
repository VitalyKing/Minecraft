/*
    Los Santos Roleplay — константы игрового режима.
    Всё, что настраивается без правки логики, живёт здесь.
*/

#if defined _rp_defines_included
    #endinput
#endif
#define _rp_defines_included

// --- Идентификация -----------------------------------------------------------
#define SERVER_NAME                 "Los Santos Roleplay"
#define GM_VERSION                  "1.0.0"
#define DB_FILE                     "roleplay.db"

// --- Экономика ---------------------------------------------------------------
#define START_MONEY                 1500
#define START_BANK                  5000
#define PAYDAY_INTERVAL_MIN         60          // минут реального времени
#define PAYDAY_BASE                 250         // базовая зарплата
#define PAYDAY_PER_LEVEL            75          // надбавка за уровень
#define BANK_INTEREST_PERCENT       2           // % на остаток в банке
#define TAX_PERCENT                 7           // налог с зарплаты
#define HOSPITAL_FEE                500         // счёт за лечение
#define PHONE_PRICE                 250
#define CALL_COST_PER_MIN           15
#define SMS_COST                    5

// --- Прогрессия --------------------------------------------------------------
#define EXP_PER_LEVEL               6           // сколько опыта нужно на уровень
#define EXP_PER_PAYDAY              1
#define MAX_LEVEL                   100

// --- Ролевые дистанции (в метрах) --------------------------------------------
#define CHAT_RANGE_NORMAL           20.0
#define CHAT_RANGE_SHOUT            40.0
#define CHAT_RANGE_WHISPER          4.0
#define CHAT_RANGE_LOW              6.0
#define CHAT_RANGE_ACTION           25.0

// --- Ограничения -------------------------------------------------------------
#define MAX_LOGIN_TRIES             3
#define MAX_HOUSES                  200
#define MAX_OWNED_VEHICLES          500
#define MAX_VEHICLES_PER_PLAYER     3
#define INJURED_SECONDS             120         // сколько лежишь «при смерти»
#define JAIL_CELL_WORLD             7
#define AFK_SECONDS                 180

// --- Фракции -----------------------------------------------------------------
#define FACTION_NONE                0
#define FACTION_POLICE              1
#define FACTION_MEDIC               2
#define FACTION_GOV                 3
#define FACTION_NEWS                4
#define FACTION_MAX                 4

// --- Работы ------------------------------------------------------------------
#define JOB_NONE                    0
#define JOB_COURIER                 1
#define JOB_TAXI                    2
#define JOB_MECHANIC                3
#define JOB_MAX                     3

// --- Уровни администрации ----------------------------------------------------
#define ADMIN_MODERATOR             1
#define ADMIN_ADMIN                 2
#define ADMIN_SENIOR                3
#define ADMIN_HEAD                  4
#define ADMIN_OWNER                 5

// --- Диалоги -----------------------------------------------------------------
#define DIALOG_UNUSED               0
#define DIALOG_REGISTER             1
#define DIALOG_LOGIN                2
#define DIALOG_STATS                3
#define DIALOG_HELP                 4
#define DIALOG_BANK                 5
#define DIALOG_BANK_DEPOSIT         6
#define DIALOG_BANK_WITHDRAW        7
#define DIALOG_BANK_TRANSFER        8
#define DIALOG_BANK_TRANSFER_SUM    9
#define DIALOG_BUYCAR               10
#define DIALOG_MYCARS               11
#define DIALOG_HOUSE_MENU           12
#define DIALOG_PHONE_BOOK           13
#define DIALOG_JOB_LIST             14
#define DIALOG_ADMIN_MENU           15
#define DIALOG_SKIN_SELECT          16
#define DIALOG_COMMANDS             17

// --- Цвета -------------------------------------------------------------------
#define COLOR_WHITE                 0xFFFFFFFF
#define COLOR_GREY                  0xAFAFAFFF
#define COLOR_DARKGREY              0x6E6E6EFF
#define COLOR_RED                   0xE04C4CFF
#define COLOR_GREEN                 0x63C46AFF
#define COLOR_LIGHTGREEN            0x9BDE9BFF
#define COLOR_YELLOW                0xF2C14EFF
#define COLOR_ORANGE                0xEE8B3AFF
#define COLOR_BLUE                  0x5B9BD5FF
#define COLOR_LIGHTBLUE             0x8FC7ECFF
#define COLOR_PURPLE                0xB07CD6FF
#define COLOR_PINK                  0xE86FB0FF
#define COLOR_ADMIN                 0x4CBBE0FF
#define COLOR_OOC                   0xB4B4B4FF
#define COLOR_ME                    0xC2A2DAFF
#define COLOR_DO                    0xB39DDBFF
#define COLOR_WHISPER               0xFFEB99FF
#define COLOR_SHOUT                 0xFFFFFFFF
#define COLOR_POLICE                0x4A90D9FF
#define COLOR_MEDIC                 0xE87C7CFF
#define COLOR_NEWS                  0xE0C56EFF
#define COLOR_GOV                   0x7FD1AEFF
#define COLOR_MONEY                 0x6BB56BFF
#define COLOR_PAYDAY                0x8ECF8EFF

// --- Ключевые точки мира -----------------------------------------------------
#define SPAWN_X                     1481.0521
#define SPAWN_Y                     -1770.5177
#define SPAWN_Z                     18.7958
#define SPAWN_A                     0.6015

#define HOSPITAL_X                  1177.4445
#define HOSPITAL_Y                  -1323.6478
#define HOSPITAL_Z                  14.1240
#define HOSPITAL_A                  272.1360

#define BANK_X                      1481.0521
#define BANK_Y                      -1770.5177
#define BANK_Z                      18.7958

#define DEALERSHIP_X                544.7255
#define DEALERSHIP_Y                -1292.4573
#define DEALERSHIP_Z                17.2422

#define JOBCENTER_X                 1479.1573
#define JOBCENTER_Y                 -1610.5372
#define JOBCENTER_Z                 13.5469

#define JAIL_X                      197.6597
#define JAIL_Y                      173.8785
#define JAIL_Z                      1003.0234

#define PD_X                        1554.8724
#define PD_Y                        -1675.6383
#define PD_Z                        16.1953
