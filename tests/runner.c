/*
 * Минимальный запускатель .amx для юнит-тестов игрового режима.
 *
 * Отличается от штатного pawnruns только тем, что подключает ещё и
 * строковую библиотеку: тестируемые функции пользуются strlen/strval/strformat.
 *
 * Собирается скриптом tests/run.sh из исходников pawn-lang/compiler.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "amx.h"
#include "amxaux.h"

static void ErrorExit(int errorcode)
{
    printf("Ошибка выполнения %d: \"%s\"\n", errorcode, aux_StrError(errorcode));
    exit(1);
}

int main(int argc, char *argv[])
{
    extern AMX_NATIVE_INFO console_Natives[];
    extern AMX_NATIVE_INFO core_Natives[];
    extern AMX_NATIVE_INFO string_Natives[];
    extern AMX_NATIVE_INFO float_Natives[];

    AMX amx;
    cell ret = 0;
    int err;

    if (argc != 2) {
        printf("Использование: %s <файл.amx>\n", argv[0]);
        return 1;
    }

    err = aux_LoadProgram(&amx, argv[1], NULL);
    if (err != AMX_ERR_NONE)
        ErrorExit(err);

    amx_Register(&amx, console_Natives, -1);
    amx_Register(&amx, string_Natives, -1);
    amx_Register(&amx, float_Natives, -1);
    err = amx_Register(&amx, core_Natives, -1);
    if (err != AMX_ERR_NONE)
        ErrorExit(err);

    err = amx_Exec(&amx, &ret, AMX_EXEC_MAIN);
    if (err != AMX_ERR_NONE)
        ErrorExit(err);

    aux_FreeProgram(&amx);
    return (int)ret;
}
