#include <stdio.h>

/* Bir kişinin sicil numarasını ve saatini bir arada tutan yapı */
struct Record /* id ve giriş çıkış saatleri aynı kişiye ait olduğu için struct kullanılır */ {
    long id;  /* sicil numarası */
    int time; /* saat (dakika cinsinden) */
};

/* Verilen kaydın sicil numarasını ve saatini yenisiyle değiştirir.
   Kaydın kendisi değişsin diye adresini (pointer) alıyoruz. */
void update_record(struct Record *record, long id, int time) {
    record->id = id;
    record->time = time;
}

int main(void) {
    FILE *in, *late, *early; /* gunluk.dat, gec.dat ve erken.dat için dosya göstericileri */
    long id;
    int hour, minute, time;
    char direction;          /* '<' giriş, '>' çıkış */

    /* Saatleri kolay karşılaştırmak için 00:00'dan itibaren geçen dakika olarak tutuyoruz */
    int work_start = 9 * 60; /* mesai başlangıcı 09:00 = 540 */
    int work_end = 17 * 60;  /* mesai bitişi 17:00 = 1020 */

    /* Başlangıçta mesai saatlerini veriyoruz, böylece sadece geç gelenler ve erken çıkanlar kaydedilir */
    struct Record latest_arrival = {0, work_start};
    struct Record earliest_departure = {0, work_end};

    /* Giriş-çıkış kayıtlarının olduğu dosyayı okumak için açılır */
    in = fopen("gunluk.dat", "r");
    if (in == NULL) {  /* dosya açılamazsa programı bitirir */
        printf("Could not open gunluk.dat\n");
        return 1;
    }

    /* Her satırda 4 değer var, 4 değer okunabildiği sürece döngü devam eder */
    while (fscanf(in, "%ld %d:%d %c", &id, &hour, &minute, &direction) == 4) {
        time = hour * 60 + minute;

        /* Giriş yaptıysa ve şimdiye kadarki en geç gelenden daha geç geldiyse */
        if (direction == '<' && time > latest_arrival.time) {
            update_record(&latest_arrival, id, time);
        /* Çıkış yaptıysa ve şimdiye kadarki en erken çıkandan daha erken çıktıysa */
        } else if (direction == '>' && time < earliest_departure.time) {
            update_record(&earliest_departure, id, time);
        }
    }
    fclose(in); /* okuma bitti, dosyayı kapatır */

    /* Sonuçları yazacağımız dosyaları açar */
    late = fopen("gec.dat", "w");
    early = fopen("erken.dat", "w");
    if (late == NULL || early == NULL) { /* biri bile açılamadıysa programı bitirir */
        printf("Could not open output files\n");
        return 1;
    }

    /* Geç gelen veya erken çıkan yoksa o dosya boş kalır */
    if (latest_arrival.time > work_start) {
        /* kişinin sicil numarası ve kaç dakika geç geldiği */
        fprintf(late, "%ld %d\n", latest_arrival.id, latest_arrival.time - work_start);
    }
    if (earliest_departure.time < work_end) {
        /* kişinin sicil numarası ve kaç dakika erken çıktığı */
        fprintf(early, "%ld %d\n", earliest_departure.id, work_end - earliest_departure.time);
    }

    /* Dosyaları kapatıp programı bitiriyoruz */
    fclose(late);
    fclose(early);
    return 0;
}
