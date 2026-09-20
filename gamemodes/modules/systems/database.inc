/*
    Слой хранения. Используется встроенный в SA-MP/open.mp SQLite,
    поэтому серверу не нужны никакие плагины.
*/

#if defined _rp_database_included
    #endinput
#endif
#define _rp_database_included

stock Database_Open()
{
    gDB = RP_DB_Open(DB_FILE);
    if (_:gDB == 0)
    {
        new failure[96];
        format(failure, sizeof(failure), "[БД] Не удалось открыть %s — сервер остановлен.", DB_FILE);
        print(failure);
        SendRconCommand("exit");
        return 0;
    }

    Database_Exec("PRAGMA journal_mode = WAL;");
    Database_Exec("PRAGMA foreign_keys = ON;");

    Database_Exec(
        "CREATE TABLE IF NOT EXISTS accounts (\
        id INTEGER PRIMARY KEY AUTOINCREMENT,\
        name TEXT NOT NULL UNIQUE COLLATE NOCASE,\
        password TEXT NOT NULL,\
        salt TEXT NOT NULL,\
        registered INTEGER DEFAULT 0,\
        lastlogin INTEGER DEFAULT 0,\
        lastip TEXT DEFAULT '',\
        adminlevel INTEGER DEFAULT 0,\
        skin INTEGER DEFAULT 26,\
        money INTEGER DEFAULT 0,\
        bank INTEGER DEFAULT 0,\
        level INTEGER DEFAULT 1,\
        exp INTEGER DEFAULT 0,\
        playtime INTEGER DEFAULT 0,\
        health REAL DEFAULT 100.0,\
        armour REAL DEFAULT 0.0,\
        x REAL DEFAULT 0.0,\
        y REAL DEFAULT 0.0,\
        z REAL DEFAULT 0.0,\
        a REAL DEFAULT 0.0,\
        interior INTEGER DEFAULT 0,\
        world INTEGER DEFAULT 0,\
        faction INTEGER DEFAULT 0,\
        rank INTEGER DEFAULT 0,\
        job INTEGER DEFAULT 0,\
        wanted INTEGER DEFAULT 0,\
        jailtime INTEGER DEFAULT 0,\
        phone INTEGER DEFAULT 0,\
        muted INTEGER DEFAULT 0,\
        warnings INTEGER DEFAULT 0\
        );");

    Database_Exec(
        "CREATE TABLE IF NOT EXISTS houses (\
        id INTEGER PRIMARY KEY AUTOINCREMENT,\
        owner_id INTEGER DEFAULT 0,\
        price INTEGER DEFAULT 100000,\
        ex REAL, ey REAL, ez REAL,\
        ix REAL, iy REAL, iz REAL,\
        interior INTEGER DEFAULT 1,\
        locked INTEGER DEFAULT 1,\
        description TEXT DEFAULT 'Дом'\
        );");

    Database_Exec(
        "CREATE TABLE IF NOT EXISTS vehicles (\
        id INTEGER PRIMARY KEY AUTOINCREMENT,\
        owner_id INTEGER NOT NULL,\
        model INTEGER NOT NULL,\
        x REAL, y REAL, z REAL, a REAL,\
        colour1 INTEGER DEFAULT 1,\
        colour2 INTEGER DEFAULT 1,\
        locked INTEGER DEFAULT 1,\
        health REAL DEFAULT 1000.0\
        );");

    Database_Exec(
        "CREATE TABLE IF NOT EXISTS bans (\
        id INTEGER PRIMARY KEY AUTOINCREMENT,\
        name TEXT COLLATE NOCASE,\
        ip TEXT DEFAULT '',\
        reason TEXT DEFAULT '',\
        admin TEXT DEFAULT '',\
        date INTEGER DEFAULT 0,\
        expires INTEGER DEFAULT 0\
        );");

    Database_Exec(
        "CREATE TABLE IF NOT EXISTS logs (\
        id INTEGER PRIMARY KEY AUTOINCREMENT,\
        stamp INTEGER,\
        category TEXT,\
        text TEXT\
        );");

    Database_Exec("CREATE INDEX IF NOT EXISTS idx_vehicles_owner ON vehicles(owner_id);");
    Database_Exec("CREATE INDEX IF NOT EXISTS idx_houses_owner ON houses(owner_id);");
    Database_Exec("CREATE INDEX IF NOT EXISTS idx_bans_name ON bans(name);");

    new ready[96];
    format(ready, sizeof(ready), "[БД] SQLite готова (%s).", DB_FILE);
    print(ready);
    return 1;
}

stock Database_Close()
{
    if (_:gDB != 0)
    {
        RP_DB_Close(gDB);
        gDB = DB:0;
    }
    return 1;
}

// Запрос без результата.
stock Database_Exec(const query[])
{
    new DBResult:result = RP_DB_Query(gDB, query);
    if (_:result != 0)
    {
        RP_DB_Free(result);
    }
    return 1;
}

// id последней вставленной строки.
stock Database_LastInsertID()
{
    new id = 0;
    new DBResult:result = RP_DB_Query(gDB, "SELECT last_insert_rowid() AS id;");
    if (_:result != 0)
    {
        if (RP_DB_RowCount(result) > 0)
        {
            id = RP_DB_FieldInt(result, "id");
        }
        RP_DB_Free(result);
    }
    return id;
}

stock Database_Log(const category[], const text[])
{
    new safeCategory[32], safeText[256], query[512];
    DB_Escape(category, safeCategory, sizeof(safeCategory));
    DB_Escape(text, safeText, sizeof(safeText));

    format(query, sizeof(query),
        "INSERT INTO logs (stamp, category, text) VALUES (%d, '%s', '%s');",
        gettime(), safeCategory, safeText);
    Database_Exec(query);
    return 1;
}
