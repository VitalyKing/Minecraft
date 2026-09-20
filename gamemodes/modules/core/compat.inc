/*
    Слой совместимости SQLite.

    open.mp экспортирует нативы как DB_Open / DB_ExecuteQuery / ...,
    классический SA-MP 0.3.7 — как db_open / db_query / ...
    Имя натива попадает в .amx на этапе компиляции, поэтому один и тот же
    бинарник не годится для обоих серверов.

    Режим выбирается при сборке:
        ./scripts/build.sh            -> open.mp   (по умолчанию)
        ./scripts/build.sh --samp     -> SA-MP 0.3.7 R2+

    Весь остальной код работает только через обёртки RP_DB_*.
*/

#if defined _rp_compat_included
    #endinput
#endif
#define _rp_compat_included

#if defined LEGACY_SAMP

    // SA-MP 0.3.7: нативы с именами в нижнем регистре.
    native DB:RP_DB_Open(const name[])                                              = db_open;
    native RP_DB_Close(DB:db)                                                       = db_close;
    native DBResult:RP_DB_Query(DB:db, const query[])                               = db_query;
    native RP_DB_Free(DBResult:result)                                              = db_free_result;
    native RP_DB_RowCount(DBResult:result)                                          = db_num_rows;
    native RP_DB_NextRow(DBResult:result)                                           = db_next_row;
    native RP_DB_FieldString(DBResult:result, const field[], output[], size = sizeof (output)) = db_get_field_assoc;
    native RP_DB_FieldInt(DBResult:result, const field[])                           = db_get_field_assoc_int;
    native Float:RP_DB_FieldFloat(DBResult:result, const field[])                   = db_get_field_assoc_float;

#else

    // open.mp: вызываем родные нативы, сохраняя их значения по умолчанию.
    stock DB:RP_DB_Open(const name[])
    {
        return DB_Open(name);
    }

    stock RP_DB_Close(DB:db)
    {
        return _:DB_Close(db);
    }

    stock DBResult:RP_DB_Query(DB:db, const query[])
    {
        return DB_ExecuteQuery(db, query);
    }

    stock RP_DB_Free(DBResult:result)
    {
        return _:DB_FreeResultSet(result);
    }

    stock RP_DB_RowCount(DBResult:result)
    {
        return DB_GetRowCount(result);
    }

    stock RP_DB_NextRow(DBResult:result)
    {
        return _:DB_SelectNextRow(result);
    }

    stock RP_DB_FieldString(DBResult:result, const field[], output[], size = sizeof (output))
    {
        return _:DB_GetFieldStringByName(result, field, output, size);
    }

    stock RP_DB_FieldInt(DBResult:result, const field[])
    {
        return DB_GetFieldIntByName(result, field);
    }

    stock Float:RP_DB_FieldFloat(DBResult:result, const field[])
    {
        return DB_GetFieldFloatByName(result, field);
    }

#endif
