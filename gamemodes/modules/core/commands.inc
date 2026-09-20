/*
    Лёгкий диспетчер команд в духе ZCMD, но без внешних include.

    Команда объявляется так:

        CMD:heal(playerid, params[])
        {
            ...
            return 1;
        }

    Диспетчер сам найдёт публичную функцию cmd_heal и вызовет её.
*/

#if defined _rp_commands_included
    #endinput
#endif
#define _rp_commands_included

#define CMD:%0(%1) \
    forward cmd_%0(%1); \
    public cmd_%0(%1)

// Параметры не переданы? (пустая строка или маркер \1)
#define isnull(%1) \
    ((!(%1[0])) || (((%1[0]) == '\1') && (!(%1[1]))))

stock Command_Dispatch(playerid, const cmdtext[])
{
    new command[40], params[144], index = 1, position = 0;

    // Имя команды: символы до первого пробела, без ведущего '/'.
    while (cmdtext[index] > ' ' && position < sizeof(command) - 1)
    {
        command[position++] = tolower(cmdtext[index++]);
    }
    command[position] = EOS;

    if (position == 0)
    {
        return 0;
    }

    while (cmdtext[index] == ' ')
    {
        index++;
    }

    if (cmdtext[index] == EOS)
    {
        params[0] = '\1';
        params[1] = EOS;
    }
    else
    {
        new copied = 0;
        while (cmdtext[index] != EOS && copied < sizeof(params) - 1)
        {
            params[copied++] = cmdtext[index++];
        }
        params[copied] = EOS;
    }

    new function[48];
    format(function, sizeof(function), "cmd_%s", command);

    if (funcidx(function) == -1)
    {
        return 0;
    }
    return CallLocalFunction(function, "is", playerid, params);
}
