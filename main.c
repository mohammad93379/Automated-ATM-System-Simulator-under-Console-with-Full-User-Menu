#include "atm.h"

int main(void)
{
    AtmSystem sys;

    accounts_init(&sys);

    while (1) {
        if (!ui_login_menu(&sys))
            break;

        ui_main_menu(&sys);
    }

    printf("\nبرنامه بسته شد.\n");
    return 0;
}
