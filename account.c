#include "atm.h"

static const char *tx_type_label(TxType type)
{
    switch (type) {
    case TX_DEPOSIT:        return "واریز";
    case TX_WITHDRAW:       return "برداشت";
    case TX_TRANSFER_OUT:   return "انتقال (خروج)";
    case TX_TRANSFER_IN:    return "انتقال (ورود)";
    default:                return "نامشخص";
    }
}

void accounts_init(AtmSystem *sys)
{
    sys->count = 0;
    sys->current_index = -1;

    if (storage_load(sys) == 0 && sys->count > 0)
        return;

    /* حساب‌های نمونه برای اولین اجرا */
    Account demo[] = {
        {"6037-9971-1234-5678", "1234", "علی رضایی",       5000000.0, {{0}}, 0},
        {"6037-9971-8765-4321", "4321", "مریم احمدی",      3200000.0, {{0}}, 0},
        {"6037-9971-1111-2222", "0000", "حسین محمدی",      1500000.0, {{0}}, 0}
    };

    for (int i = 0; i < 3; i++) {
        sys->accounts[i] = demo[i];
        sys->count++;
    }
    storage_save(sys);
}

Account *account_find_by_card(AtmSystem *sys, const char *card)
{
    for (int i = 0; i < sys->count; i++) {
        if (strcmp(sys->accounts[i].card_number, card) == 0)
            return &sys->accounts[i];
    }
    return NULL;
}

int account_login(AtmSystem *sys, const char *card, const char *pin)
{
    for (int i = 0; i < sys->count; i++) {
        if (strcmp(sys->accounts[i].card_number, card) == 0 &&
            strcmp(sys->accounts[i].pin, pin) == 0) {
            sys->current_index = i;
            return 1;
        }
    }
    return 0;
}

void account_logout(AtmSystem *sys)
{
    sys->current_index = -1;
}

Account *account_current(AtmSystem *sys)
{
    if (sys->current_index < 0 || sys->current_index >= sys->count)
        return NULL;
    return &sys->accounts[sys->current_index];
}

int account_change_pin(Account *acc, const char *old_pin, const char *new_pin)
{
    if (strcmp(acc->pin, old_pin) != 0)
        return 0;
    if (strlen(new_pin) != PIN_LENGTH)
        return 0;

    for (int i = 0; i < PIN_LENGTH; i++) {
        if (!isdigit((unsigned char)new_pin[i]))
            return 0;
    }

    strncpy(acc->pin, new_pin, PIN_LENGTH);
    acc->pin[PIN_LENGTH] = '\0';
    return 1;
}

void account_add_transaction(Account *acc, TxType type, double amount, const char *desc)
{
    if (acc->tx_count >= MAX_TRANSACTIONS) {
        memmove(&acc->history[0], &acc->history[1],
                (MAX_TRANSACTIONS - 1) * sizeof(Transaction));
        acc->tx_count = MAX_TRANSACTIONS - 1;
    }

    Transaction *tx = &acc->history[acc->tx_count++];
    tx->type = type;
    tx->amount = amount;
    tx->timestamp = time(NULL);
    strncpy(tx->description, desc, sizeof(tx->description) - 1);
    tx->description[sizeof(tx->description) - 1] = '\0';
}

const char *account_tx_label(TxType type)
{
    return tx_type_label(type);
}
