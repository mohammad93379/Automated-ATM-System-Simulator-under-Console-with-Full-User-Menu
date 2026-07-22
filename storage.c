#include "atm.h"

int storage_load(AtmSystem *sys)
{
    FILE *f = fopen(DATA_FILE, "rb");
    if (!f)
        return -1;

    if (fread(&sys->count, sizeof(int), 1, f) != 1) {
        fclose(f);
        return -1;
    }

    if (sys->count < 0 || sys->count > MAX_ACCOUNTS) {
        fclose(f);
        return -1;
    }

    if (fread(sys->accounts, sizeof(Account), (size_t)sys->count, f) != (size_t)sys->count) {
        fclose(f);
        return -1;
    }

    fclose(f);
    return 0;
}

int storage_save(const AtmSystem *sys)
{
    FILE *f = fopen(DATA_FILE, "wb");
    if (!f)
        return -1;

    if (fwrite(&sys->count, sizeof(int), 1, f) != 1) {
        fclose(f);
        return -1;
    }

    if (fwrite(sys->accounts, sizeof(Account), (size_t)sys->count, f) != (size_t)sys->count) {
        fclose(f);
        return -1;
    }

    fclose(f);
    return 0;
}
