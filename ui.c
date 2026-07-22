#include "atm.h"

static void ui_print_line(void)
{
    printf("========================================\n");
}

void ui_clear(void)
{
    printf("\033[2J\033[H");
    fflush(stdout);
}

void ui_pause(void)
{
    printf("\nبرای ادامه Enter را بزنید...");
    getchar();
}

int ui_read_int(const char *prompt)
{
    char buf[32];
    ui_read_string(prompt, buf, sizeof(buf));
    return atoi(buf);
}

double ui_read_amount(const char *prompt)
{
    char buf[32];
    ui_read_string(prompt, buf, sizeof(buf));
    return atof(buf);
}

void ui_read_string(const char *prompt, char *buf, int size)
{
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }

    if (strchr(buf, '\n') == NULL) {
        int extra;
        while ((extra = getchar()) != '\n' && extra != EOF)
            ;
    }

    buf[strcspn(buf, "\n")] = '\0';
}

void ui_read_pin(const char *prompt, char *buf)
{
    printf("%s", prompt);
    for (int i = 0; i < PIN_LENGTH; i++) {
        int ch = getchar();
        if (ch == '\n' || ch == EOF) {
            buf[i] = '\0';
            return;
        }
        buf[i] = (char)ch;
        putchar('*');
    }
    buf[PIN_LENGTH] = '\0';
    putchar('\n');
    int extra;
    while ((extra = getchar()) != '\n' && extra != EOF)
        ;
}

void ui_show_welcome(void)
{
    ui_clear();
    ui_print_line();
    printf("     شبیه‌ساز خودپرداز (ATM)\n");
    ui_print_line();
    printf("  نسخه آموزشی - معماری ساده\n");
    ui_print_line();
}

int ui_login_menu(AtmSystem *sys)
{
    char card[CARD_LENGTH];
    char pin[PIN_LENGTH + 1];
    int attempts = 3;

    ui_show_welcome();
    printf("\n--- ورود به سیستم ---\n\n");

    while (attempts > 0) {
        ui_read_string("شماره کارت: ", card, sizeof(card));
        ui_read_pin("رمز عبور (۴ رقم): ", pin);

        if (account_login(sys, card, pin)) {
            Account *acc = account_current(sys);
            printf("\nخوش آمدید، %s!\n", acc->holder_name);
            ui_pause();
            return 1;
        }

        attempts--;
        printf("\nشماره کارت یا رمز اشتباه است. تلاش باقی‌مانده: %d\n", attempts);
    }

    printf("\nکارت شما مسدود شد. لطفاً با بانک تماس بگیرید.\n");
    ui_pause();
    return 0;
}

void ui_show_balance(const Account *acc)
{
    ui_clear();
    ui_print_line();
    printf("  موجودی حساب\n");
    ui_print_line();
    printf("صاحب حساب: %s\n", acc->holder_name);
    printf("شماره کارت: %s\n", acc->card_number);
    printf("موجودی: %.0f ریال\n", acc->balance);
    ui_print_line();
}

void ui_show_history(const Account *acc)
{
    ui_clear();
    ui_print_line();
    printf("  تاریخچه تراکنش‌ها\n");
    ui_print_line();

    if (acc->tx_count == 0) {
        printf("تراکنشی ثبت نشده است.\n");
        ui_print_line();
        return;
    }

    for (int i = acc->tx_count - 1; i >= 0; i--) {
        const Transaction *tx = &acc->history[i];
        char time_buf[32];
        struct tm *tm_info = localtime(&tx->timestamp);

        strftime(time_buf, sizeof(time_buf), "%Y/%m/%d %H:%M", tm_info);
        printf("[%s] %s | %.0f ریال | %s\n",
               time_buf,
               account_tx_label(tx->type),
               tx->amount,
               tx->description);
    }
    ui_print_line();
}

static void ui_handle_withdraw(AtmSystem *sys)
{
    Account *acc = account_current(sys);
    double amount = ui_read_amount("\nمبلغ برداشت (ریال): ");
    int result = transaction_withdraw(acc, amount);

    switch (result) {
    case 0:
        printf("\nبرداشت با موفقیت انجام شد.\n");
        printf("موجودی جدید: %.0f ریال\n", acc->balance);
        storage_save(sys);
        break;
    case -1:
        printf("\nحداقل مبلغ برداشت ۱۰,۰۰۰ ریال است.\n");
        break;
    case -2:
        printf("\nحداکثر مبلغ برداشت ۵,۰۰۰,۰۰۰ ریال است.\n");
        break;
    case -3:
        printf("\nموجودی کافی نیست.\n");
        break;
    }
    ui_pause();
}

static void ui_handle_deposit(AtmSystem *sys)
{
    Account *acc = account_current(sys);
    double amount = ui_read_amount("\nمبلغ واریز (ریال): ");
    int result = transaction_deposit(acc, amount);

    if (result == 0) {
        printf("\nواریز با موفقیت انجام شد.\n");
        printf("موجودی جدید: %.0f ریال\n", acc->balance);
        storage_save(sys);
    } else {
        printf("\nمبلغ وارد شده نامعتبر است.\n");
    }
    ui_pause();
}

static void ui_handle_transfer(AtmSystem *sys)
{
    Account *from = account_current(sys);
    char card[CARD_LENGTH];
    double amount;

    ui_read_string("\nشماره کارت مقصد: ", card, sizeof(card));
    Account *to = account_find_by_card(sys, card);

    if (!to) {
        printf("\nحساب مقصد یافت نشد.\n");
        ui_pause();
        return;
    }

    amount = ui_read_amount("مبلغ انتقال (ریال): ");
    int result = transaction_transfer(from, to, amount);

    switch (result) {
    case 0:
        printf("\nانتقال با موفقیت انجام شد.\n");
        printf("موجودی جدید: %.0f ریال\n", from->balance);
        storage_save(sys);
        break;
    case -1:
        printf("\nامکان انتقال به حساب خود وجود ندارد.\n");
        break;
    case -2:
        printf("\nمبلغ وارد شده نامعتبر است.\n");
        break;
    case -3:
        printf("\nموجودی کافی نیست.\n");
        break;
    }
    ui_pause();
}

static void ui_handle_change_pin(AtmSystem *sys)
{
    Account *acc = account_current(sys);
    char old_pin[PIN_LENGTH + 1];
    char new_pin[PIN_LENGTH + 1];
    char confirm[PIN_LENGTH + 1];

    ui_read_pin("\nرمز فعلی: ", old_pin);
    ui_read_pin("رمز جدید: ", new_pin);
    ui_read_pin("تکرار رمز جدید: ", confirm);

    if (strcmp(new_pin, confirm) != 0) {
        printf("\nرمز جدید و تکرار آن یکسان نیست.\n");
        ui_pause();
        return;
    }

    if (account_change_pin(acc, old_pin, new_pin)) {
        printf("\nرمز عبور با موفقیت تغییر کرد.\n");
        storage_save(sys);
    } else {
        printf("\nتغییر رمز ناموفق بود. رمز فعلی اشتباه یا رمز جدید نامعتبر است.\n");
    }
    ui_pause();
}

void ui_main_menu(AtmSystem *sys)
{
    int choice;

    do {
        Account *acc = account_current(sys);
        ui_clear();
        ui_print_line();
        printf("  منوی اصلی\n");
        ui_print_line();
        printf("کاربر: %s\n", acc->holder_name);
        printf("موجودی: %.0f ریال\n\n", acc->balance);
        printf("  1. مشاهده موجودی\n");
        printf("  2. برداشت وجه\n");
        printf("  3. واریز وجه\n");
        printf("  4. انتقال وجه\n");
        printf("  5. تغییر رمز عبور\n");
        printf("  6. تاریخچه تراکنش‌ها\n");
        printf("  0. خروج از حساب\n");
        ui_print_line();

        choice = ui_read_int("انتخاب شما: ");

        switch (choice) {
        case 1:
            ui_show_balance(acc);
            ui_pause();
            break;
        case 2:
            ui_handle_withdraw(sys);
            break;
        case 3:
            ui_handle_deposit(sys);
            break;
        case 4:
            ui_handle_transfer(sys);
            break;
        case 5:
            ui_handle_change_pin(sys);
            break;
        case 6:
            ui_show_history(acc);
            ui_pause();
            break;
        case 0:
            account_logout(sys);
            printf("\nاز حساب خارج شدید. خدانگهدار!\n");
            ui_pause();
            break;
        default:
            printf("\nگزینه نامعتبر است.\n");
            ui_pause();
            break;
        }
    } while (choice != 0);
}
