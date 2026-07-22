#include "atm.h"

#define MIN_WITHDRAW  10000.0
#define MAX_WITHDRAW  5000000.0

int transaction_withdraw(Account *acc, double amount)
{
    if (amount < MIN_WITHDRAW)
        return -1; /* کمتر از حداقل */
    if (amount > MAX_WITHDRAW)
        return -2; /* بیشتر از سقف برداشت */
    if (amount > acc->balance)
        return -3; /* موجودی کافی نیست */

    acc->balance -= amount;
    account_add_transaction(acc, TX_WITHDRAW, amount, "برداشت از خودپرداز");
    return 0;
}

int transaction_deposit(Account *acc, double amount)
{
    if (amount <= 0)
        return -1;

    acc->balance += amount;
    account_add_transaction(acc, TX_DEPOSIT, amount, "واریز به حساب");
    return 0;
}

int transaction_transfer(Account *from, Account *to, double amount)
{
    char desc[80];

    if (from == to)
        return -1; /* انتقال به خود */
    if (amount <= 0)
        return -2;
    if (amount > from->balance)
        return -3; /* موجودی کافی نیست */

    from->balance -= amount;
    to->balance += amount;

    snprintf(desc, sizeof(desc), "انتقال به %s", to->holder_name);
    account_add_transaction(from, TX_TRANSFER_OUT, amount, desc);

    snprintf(desc, sizeof(desc), "انتقال از %s", from->holder_name);
    account_add_transaction(to, TX_TRANSFER_IN, amount, desc);

    return 0;
}
