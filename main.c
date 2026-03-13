#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// NOT: Geliştirme ortamı macOS olduğu için testler "/var/log/system.log" ile yapılmıştır.
// Linux ortamına taşındığında "filePath" değişkeni "/var/log/syslog" olarak güncellenmelidir.

// Her bir log satırını temsil eden düğüm yapısı
struct LogNode {
    char logData[1024];       // Log içeriği için karakter dizisi
    struct LogNode* next;     // Bir sonraki düğümün adresi
    struct LogNode* prev;     // Bir önceki düğümün adresi
};

// Yeni bir düğüm oluşturma fonksiyonu (Bellekte yer ayırır)
struct LogNode* createNode(char* data) {
    struct LogNode* newNode = (struct LogNode*)malloc(sizeof(struct LogNode));
    if (newNode == NULL) {
        printf("Bellek hatasi!\n");
        return NULL;
    }
    strncpy(newNode->logData, data, 1024);
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

// Listeye log ekleme fonksiyonu (Listenin sonuna ekler)
void addLog(struct LogNode** head, struct LogNode** tail, char* data) {
    struct LogNode* newNode = createNode(data);
    if (*head == NULL) {
        *head = *tail = newNode;
    } else {
        (*tail)->next = newNode;
        newNode->prev = *tail;
        *tail = newNode;
    }
}

// Listeyi ekrana yazdırma fonksiyonu
void printLogs(struct LogNode* head) {
    struct LogNode* temp = head;
    int count = 1;
    printf("\n--- Linux Syslog Kayitlari (Bagli Liste) ---\n");
    while (temp != NULL) {
        printf("[%d] %s", count++, temp->logData);
        temp = temp->next;
    }
}

// Belleği serbest bırakma (Memory Management)
void freeList(struct LogNode* head) {
    struct LogNode* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    struct LogNode* head = NULL;
    struct LogNode* tail = NULL;

    // Mac için: "/var/log/system.log" | Linux için: "/var/log/syslog"
    const char* filePath = "/var/log/system.log";
    FILE* file = fopen(filePath, "r");

    if (file == NULL) {
        printf("Hata: Dosya acilamadi! Lutfen 'sudo' yetkisi veya dosya yolunu kontrol edin.\n");
        return 1;
    }

    char line[1024];
    int limit = 20; // Videoda göstermek için ilk 20 satırı alıyoruz
    while (fgets(line, sizeof(line), file) && limit > 0) {
        addLog(&head, &tail, line);
        limit--;
    }

    fclose(file);
    printLogs(head);
    freeList(head); // Program bitmeden belleği temizle

    return 0;
}