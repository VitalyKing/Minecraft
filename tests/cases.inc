// Проверки чистой логики: разбор параметров команд, форматирование, экранирование.

new gFailed = 0;
new gPassed = 0;

/*
    Побайтовое сравнение с маской 0xFF.

    В боевой сборке строки собирает натив format() из SA-MP, а под тестовым
    интерпретатором его подменяет стандартный strformat(), который расширяет
    байты старше 127 со знаком. Маска убирает ровно эту разницу заглушки,
    ничего не скрывая в самом сравнении текста.
*/
SameText(const got[], const want[])
{
    new i = 0;
    for ( ; got[i] != EOS && want[i] != EOS; i++)
    {
        if ((got[i] & 0xFF) != (want[i] & 0xFF))
        {
            return 0;
        }
    }
    return (got[i] == EOS && want[i] == EOS);
}

CheckStr(const label[], const got[], const want[])
{
    if (SameText(got, want))
    {
        gPassed++;
    }
    else
    {
        gFailed++;
        printf("  FAIL %s: got \"%s\", want \"%s\"\n", label, got, want);
    }
}

CheckInt(const label[], got, want)
{
    if (got == want)
    {
        gPassed++;
    }
    else
    {
        gFailed++;
        printf("  FAIL %s: got %d, want %d\n", label, got, want);
    }
}

main()
{
    new buffer[64];

    // --- FormatNumber / FormatMoney ---
    FormatNumber(0, buffer, sizeof(buffer));            CheckStr("number 0", buffer, "0");
    FormatNumber(7, buffer, sizeof(buffer));            CheckStr("number 7", buffer, "7");
    FormatNumber(100, buffer, sizeof(buffer));          CheckStr("number 100", buffer, "100");
    FormatNumber(1000, buffer, sizeof(buffer));         CheckStr("number 1000", buffer, "1,000");
    FormatNumber(1234567, buffer, sizeof(buffer));      CheckStr("number 1234567", buffer, "1,234,567");
    FormatNumber(-4200, buffer, sizeof(buffer));        CheckStr("number -4200", buffer, "-4,200");
    FormatMoney(15000, buffer, sizeof(buffer));         CheckStr("money 15000", buffer, "$15,000");

    // --- FormatDuration ---
    FormatDuration(45, buffer, sizeof(buffer));         CheckStr("dur 45", buffer, "45 сек");
    FormatDuration(90, buffer, sizeof(buffer));         CheckStr("dur 90", buffer, "1 мин 30 сек");
    FormatDuration(7500, buffer, sizeof(buffer));       CheckStr("dur 7500", buffer, "2 ч 05 мин");

    // --- IsNumericStr ---
    CheckInt("numeric 123",   _:IsNumericStr("123"), 1);
    CheckInt("numeric -5",    _:IsNumericStr("-5"), 1);
    CheckInt("numeric empty", _:IsNumericStr(""), 0);
    CheckInt("numeric 12a",   _:IsNumericStr("12a"), 0);
    CheckInt("numeric -",     _:IsNumericStr("-"), 0);
    CheckInt("numeric 1 2",   _:IsNumericStr("1 2"), 0);

    // --- DB_Escape: кавычка должна удваиваться ---
    DB_Escape("Ivan", buffer, sizeof(buffer));          CheckStr("escape plain", buffer, "Ivan");
    DB_Escape("O'Brien", buffer, sizeof(buffer));       CheckStr("escape quote", buffer, "O''Brien");
    DB_Escape("';DROP TABLE accounts;--", buffer, sizeof(buffer));
    CheckStr("escape injection", buffer, "'';DROP TABLE accounts;--");

    // --- IsValidRPName ---
    CheckInt("name Ivan_Petrov",  _:IsValidRPName("Ivan_Petrov"), 1);
    CheckInt("name NoUnderscore", _:IsValidRPName("IvanPetrov"), 0);
    CheckInt("name two_under_s",  _:IsValidRPName("A_B_C"), 0);
    CheckInt("name leading",      _:IsValidRPName("_Petrov"), 0);
    CheckInt("name trailing",     _:IsValidRPName("Ivan_"), 0);
    CheckInt("name digits",       _:IsValidRPName("Ivan_P3trov"), 0);
    CheckInt("name short",        _:IsValidRPName("A_B"), 0);

    // --- Разбор параметров ---
    CheckInt("count empty",   CountParams("\1"), 0);
    CheckInt("count one",     CountParams("5"), 1);
    CheckInt("count three",   CountParams("5 100 hello"), 3);
    CheckInt("count spaces",  CountParams("  5   100  "), 2);

    CheckInt("param missing", _:GetParamStr("\1", 0, buffer, sizeof(buffer)), 0);
    CheckStr("param missing clears", buffer, "");

    GetParamStr("5 100 привет мир", 0, buffer, sizeof(buffer));
    CheckStr("param 0", buffer, "5");
    GetParamStr("5 100 привет мир", 1, buffer, sizeof(buffer));
    CheckStr("param 1", buffer, "100");
    CheckInt("param out of range", _:GetParamStr("5 100", 5, buffer, sizeof(buffer)), 0);

    GetParamRest("5 100 привет мир", 2, buffer, sizeof(buffer));
    CheckStr("rest from 2", buffer, "привет мир");
    GetParamRest("  5   sto lat  ", 1, buffer, sizeof(buffer));
    CheckStr("rest skips spaces", buffer, "sto lat  ");
    CheckInt("rest missing", _:GetParamRest("\1", 1, buffer, sizeof(buffer)), 0);

    CheckInt("int param",          GetParamInt("5 100", 1, -1), 100);
    CheckInt("int param default",  GetParamInt("5 abc", 1, -1), -1);
    CheckInt("int param absent",   GetParamInt("\1", 0, -7), -7);
    CheckInt("int param negative", GetParamInt("-42", 0, 0), -42);

    printf("\n");
    printf("пройдено: %d, провалено: %d\n", gPassed, gFailed);
    if (gFailed > 0)
    {
        printf("ТЕСТЫ НЕ ПРОШЛИ\n");
        return 1;
    }
    printf("все проверки пройдены\n");
    return 0;
}
