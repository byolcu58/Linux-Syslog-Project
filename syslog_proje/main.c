#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/**
 * @struct SyslogNode
 * Her bir sistem günlüðünü (log) temsil eden Baðlý Liste düðümü.
 * Neden Baðlý Liste? Log sayýsý önceden bilinmediði için dinamik büyüme saðlar.
 */
typedef struct SyslogNode {
    char log_message[1024];      // Log içeriði (Mesaj, zaman damgasý vb.)
    struct SyslogNode* next_log; // Bir sonraki log düðümüne iþaretçi
} SyslogNode;

/**
 * Sisteme yeni bir log düðümü ekler.
 * @param head Listenin baþlangýç adresini tutan iþaretçi.
 * @param data Dosyadan okunan log satýrý.
 */
void append_log_node(SyslogNode** head_ref, char* data) {
    SyslogNode* new_node = (SyslogNode*)malloc(sizeof(SyslogNode));
    if (new_node == NULL) {
        printf("Bellek hatasi!\n");
        return;
    }

    strncpy(new_node->log_message, data, 1024);
    new_node->next_log = NULL;

    // Liste boþsa ilk düðüm yapýlýr
    if (*head_ref == NULL) {
        *head_ref = new_node;
        return;
    }

    // Listenin sonuna kadar git (O(n) karmaþýklýðý)
    SyslogNode* last = *head_ref;
    while (last->next_log != NULL) {
        last = last->next_log;
    }
    last->next_log = new_node;
}

/**
 * Baðlý listedeki tüm loglarý ekrana yazdýrýr.
 */
void display_logs(SyslogNode* node) {
    printf("\n--- BAGLI LISTE UZERINDEKI SYSLOG KAYITLARI ---\n");
    int count = 1;
    while (node != NULL) {
        printf("[%d] %s", count++, node->log_message);
        node = node->next_log;
    }
}

/**
 * Bellek sýzýntýsýný önlemek için listeyi temizler.
 */
void free_list(SyslogNode* head) {
    SyslogNode* temp;
    while (head != NULL) {
        temp = head;
        head = head->next_log;
        free(temp);
    }
}

int main() {
    SyslogNode* log_list_head = NULL;
    
    // Linux sistemlerinde syslog dosyasý genellikle /var/log/syslog altýndadýr.
    // Test amaçlý kendi oluþturduðumuz bir log dosyasýný veya mevcut sistemi okuyabiliriz.
    const char* filepath = "/var/log/syslog"; 
    FILE* file_ptr = fopen(filepath, "r");

    if (file_ptr == NULL) {
        printf("Hata: %s dosyasi acilamadi! (Sudo yetkisi gerekebilir)\n", filepath);
        return 1;
    }

    char buffer[1024];
    int line_limit = 20; // Video demosu için ilk 20 satýrý alalým

    while (fgets(buffer, sizeof(buffer), file_ptr) && line_limit > 0) {
        append_log_node(&log_list_head, buffer);
        line_limit--;
    }

    fclose(file_ptr);

    // Baðlý liste yapýsýný görselleþtir ve yazdýr
    display_logs(log_list_head);

    // Program kapanmadan belleði serbest býrak
    free_list(log_list_head);

    return 0;
}
