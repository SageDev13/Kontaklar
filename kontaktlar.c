#include <stdio.h>
#include <string.h>

#define MAX 50   // ko'pi bilan nechta kontakt saqlaymiz

// bitta kontakt: ism va telefon raqam
struct Kontakt {
    char ism[50];
    char tel[20];
};

struct Kontakt kontaktlar[MAX];
int soni = 0;   // hozir nechta kontakt bor

// fgets oxiriga '\n' qo'shib qo'yadi, shuni olib tashlaymiz
void enter_olib_tashla(char *s)
{
    s[strcspn(s, "\n")] = '\0';
}

void qoshish()
{
    if (soni == MAX) {
        printf("Joy qolmadi!\n");
        return;
    }

    printf("Ism: ");
    fgets(kontaktlar[soni].ism, 50, stdin);
    enter_olib_tashla(kontaktlar[soni].ism);

    printf("Telefon: ");
    fgets(kontaktlar[soni].tel, 20, stdin);
    enter_olib_tashla(kontaktlar[soni].tel);

    // ism bo'sh bo'lsa saqlamaymiz
    if (strlen(kontaktlar[soni].ism) == 0) {
        printf("Ism bo'sh bo'lmasligi kerak\n");
        return;
    }

    soni++;
    printf("Saqlandi!\n");
}

void royxat()
{
    if (soni == 0) {
        printf("Hali kontakt yo'q\n");
        return;
    }

    printf("\n--- Kontaktlar (%d ta) ---\n", soni);
    for (int i = 0; i < soni; i++) {
        printf("%d. %-20s %s\n", i + 1, kontaktlar[i].ism, kontaktlar[i].tel);
    }
}

void qidirish()
{
    char soz[50];
    int topildi = 0;

    printf("Kimni qidiramiz: ");
    fgets(soz, 50, stdin);
    enter_olib_tashla(soz);

    for (int i = 0; i < soni; i++) {
        // strstr ism ichida shu so'z bormi tekshiradi
        // masalan "Ali" yozilsa "Alisher" ham chiqadi
        if (strstr(kontaktlar[i].ism, soz) != NULL) {
            printf("%-20s %s\n", kontaktlar[i].ism, kontaktlar[i].tel);
            topildi = 1;
        }
    }

    if (!topildi)
        printf("Hech kim topilmadi\n");
}

int main()
{
    int tanlov;

    do {
        printf("\n=== KONTAKTLAR ===\n");
        printf("1. Qo'shish\n");
        printf("2. Ro'yxat\n");
        printf("3. Qidirish\n");
        printf("0. Chiqish\n");
        printf("Tanlang: ");

        scanf("%d", &tanlov);
        getchar(); // scanf dan keyin qolgan '\n' ni yeb yuboramiz, aks holda fgets ishlamaydi

        switch (tanlov) {
            case 1: qoshish(); break;
            case 2: royxat(); break;
            case 3: qidirish(); break;
            case 0: printf("Xayr!\n"); break;
            default: printf("Bunday bo'lim yo'q\n");
        }
    } while (tanlov != 0);

    return 0;
}
