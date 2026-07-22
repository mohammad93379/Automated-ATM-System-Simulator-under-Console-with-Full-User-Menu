#ifndef ATM_H
#define ATM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_ACCOUNTS       10
#define MAX_TRANSACTIONS   50
#define PIN_LENGTH         4
#define NAME_LENGTH        50
#define CARD_LENGTH        32
#define DATA_FILE          "accounts.dat"

typedef enum {
    TX_DEPOSIT,
    TX_WITHDRAW,
    TX_TRANSFER_OUT,
    TX_TRANSFER_IN
} TxType;

typedef struct {
    TxType type;
    double amount;
    char description[80];
    time_t timestamp;
} Transaction;

typedef struct {
    char card_number[CARD_LENGTH];
    char pin[PIN_LENGTH + 1];
    char holder_name[NAME_LENGTH];
    double balance;
    Transaction history[MAX_TRANSACTIONS];
    int tx_count;
} Account;

typedef struct {
    Account accounts[MAX_ACCOUNTS];
    int count;
    int current_index;
} AtmSystem;

/* account.c */
void     accounts_init(AtmSystem *sys);
Account *account_find_by_card(AtmSystem *sys, const char *card);
int      account_login(AtmSystem *sys, const char *card, const char *pin);
void     account_logout(AtmSystem *sys);
Account *account_current(AtmSystem *sys);
int      account_change_pin(Account *acc, const char *old_pin, const char *new_pin);
void     account_add_transaction(Account *acc, TxType type, double amount, const char *desc);
const char *account_tx_label(TxType type);

/* transaction.c */
int transaction_withdraw(Account *acc, double amount);
int transaction_deposit(Account *acc, double amount);
int transaction_transfer(Account *from, Account *to, double amount);

/* storage.c */
int  storage_load(AtmSystem *sys);
int  storage_save(const AtmSystem *sys);

/* ui.c */
void ui_clear(void);
void ui_pause(void);
int  ui_read_int(const char *prompt);
double ui_read_amount(const char *prompt);
void ui_read_string(const char *prompt, char *buf, int size);
void ui_read_pin(const char *prompt, char *buf);
void ui_show_welcome(void);
int  ui_login_menu(AtmSystem *sys);
void ui_main_menu(AtmSystem *sys);
void ui_show_balance(const Account *acc);
void ui_show_history(const Account *acc);

#endif
