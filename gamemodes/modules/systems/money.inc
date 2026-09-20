/*
    Экономика: зарплата, банк, переводы.
*/

#if defined _rp_money_included
    #endinput
#endif
#define _rp_money_included

stock Money_Payday(playerid)
{
    new salary   = PAYDAY_BASE + PAYDAY_PER_LEVEL * gPlayer[playerid][pLevel];
    new faction  = gPlayer[playerid][pFaction];

    if (faction != FACTION_NONE)
    {
        salary += gFaction[faction][fSalary];
    }
    if (gPlayer[playerid][pJob] != JOB_NONE)
    {
        salary += 150;
    }

    new tax      = (salary * TAX_PERCENT) / 100;
    new interest = (gPlayer[playerid][pBank] * BANK_INTEREST_PERCENT) / 100;
    new net      = salary - tax;

    gPlayer[playerid][pBank] += net + interest;
    GiveExperience(playerid, EXP_PER_PAYDAY);

    new line[160], amount[24];

    SendClientMessage(playerid, COLOR_PAYDAY, "|___________ ЗАРПЛАТА ___________|");

    FormatMoney(salary, amount, sizeof(amount));
    format(line, sizeof(line), "  Начислено:      %s", amount);
    SendClientMessage(playerid, COLOR_WHITE, line);

    FormatMoney(tax, amount, sizeof(amount));
    format(line, sizeof(line), "  Налог (%d%%):     -%s", TAX_PERCENT, amount);
    SendClientMessage(playerid, COLOR_GREY, line);

    FormatMoney(interest, amount, sizeof(amount));
    format(line, sizeof(line), "  Проценты (%d%%):  %s", BANK_INTEREST_PERCENT, amount);
    SendClientMessage(playerid, COLOR_GREY, line);

    FormatMoney(gPlayer[playerid][pBank], amount, sizeof(amount));
    format(line, sizeof(line), "  Баланс:         %s", amount);
    SendClientMessage(playerid, COLOR_MONEY, line);

    SendClientMessage(playerid, COLOR_PAYDAY, "|________________________________|");

    Account_Save(playerid);
    return 1;
}

stock Money_Deposit(playerid, amount)
{
    if (amount <= 0)
    {
        return SendError(playerid, "Сумма должна быть больше нуля.");
    }
    if (gPlayer[playerid][pMoney] < amount)
    {
        return SendError(playerid, "У вас нет такой суммы наличными.");
    }

    GivePlayerCash(playerid, -amount);
    gPlayer[playerid][pBank] += amount;

    new text[128], sum[24], balance[24];
    FormatMoney(amount, sum, sizeof(sum));
    FormatMoney(gPlayer[playerid][pBank], balance, sizeof(balance));
    format(text, sizeof(text), "Внесено %s. Баланс: %s", sum, balance);
    SendSuccess(playerid, text);

    Account_Save(playerid);
    return 1;
}

stock Money_Withdraw(playerid, amount)
{
    if (amount <= 0)
    {
        return SendError(playerid, "Сумма должна быть больше нуля.");
    }
    if (gPlayer[playerid][pBank] < amount)
    {
        return SendError(playerid, "На счёте недостаточно средств.");
    }

    gPlayer[playerid][pBank] -= amount;
    GivePlayerCash(playerid, amount);

    new text[128], sum[24], balance[24];
    FormatMoney(amount, sum, sizeof(sum));
    FormatMoney(gPlayer[playerid][pBank], balance, sizeof(balance));
    format(text, sizeof(text), "Снято %s. Баланс: %s", sum, balance);
    SendSuccess(playerid, text);

    Account_Save(playerid);
    return 1;
}

stock Money_Transfer(playerid, targetid, amount)
{
    if (amount <= 0)
    {
        return SendError(playerid, "Сумма должна быть больше нуля.");
    }
    if (gPlayer[playerid][pBank] < amount)
    {
        return SendError(playerid, "На счёте недостаточно средств.");
    }

    gPlayer[playerid][pBank] -= amount;
    gPlayer[targetid][pBank] += amount;

    new text[160], sum[24];
    FormatMoney(amount, sum, sizeof(sum));

    format(text, sizeof(text), "Перевод %s игроку %s выполнен.", sum, GetRPName(targetid));
    SendSuccess(playerid, text);

    format(text, sizeof(text), "На ваш счёт поступило %s от %s.", sum, GetRPName(playerid));
    SendClientMessage(targetid, COLOR_MONEY, text);

    format(text, sizeof(text), "%s перевёл %s игроку %s", GetName(playerid), sum, GetName(targetid));
    Database_Log("bank", text);

    Account_Save(playerid);
    Account_Save(targetid);
    return 1;
}

stock Money_HandCash(playerid, targetid, amount)
{
    if (amount <= 0)
    {
        return SendError(playerid, "Сумма должна быть больше нуля.");
    }
    if (gPlayer[playerid][pMoney] < amount)
    {
        return SendError(playerid, "У вас нет такой суммы наличными.");
    }
    if (!IsPlayerNearPlayer(playerid, targetid, 5.0))
    {
        return SendError(playerid, "Игрок должен быть рядом с вами.");
    }

    GivePlayerCash(playerid, -amount);
    GivePlayerCash(targetid, amount);

    new text[160], sum[24];
    FormatMoney(amount, sum, sizeof(sum));

    format(text, sizeof(text), "Вы передали %s игроку %s.", sum, GetRPName(targetid));
    SendSuccess(playerid, text);

    format(text, sizeof(text), "%s передал вам %s.", GetRPName(playerid), sum);
    SendClientMessage(targetid, COLOR_MONEY, text);

    format(text, sizeof(text), "* %s передаёт деньги из рук в руки.", GetRPName(playerid));
    SendNearbyMessage(playerid, COLOR_ME, CHAT_RANGE_ACTION, text);

    format(text, sizeof(text), "%s передал %s игроку %s", GetName(playerid), sum, GetName(targetid));
    Database_Log("cash", text);

    Account_Save(playerid);
    Account_Save(targetid);
    return 1;
}


stock Money_ShowBankMenu(playerid)
{
    new body[400], cash[24], balance[24];
    FormatMoney(gPlayer[playerid][pMoney], cash, sizeof(cash));
    FormatMoney(gPlayer[playerid][pBank], balance, sizeof(balance));

    format(body, sizeof(body),
        "{FFFFFF}Наличные: {63C46A}%s{FFFFFF}\nНа счёте: {63C46A}%s{FFFFFF}\n\nВыберите операцию:",
        cash, balance);

    SendClientMessage(playerid, COLOR_GREY, body);

    ShowPlayerDialog(playerid, DIALOG_BANK, DIALOG_STYLE_LIST, "Банк Лос-Сантоса",
        "Внести наличные\nСнять со счёта\nПеревести игроку\nЗакрыть", "Выбрать", "Отмена");
    return 1;
}
