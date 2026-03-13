# Linux-Syslog-Linked-List
"Linux Syslog verilerini analiz eden ve Çift Yönlü Bağlı Liste (Doubly Linked List) veri yapısı ile dinamik bellek yönetimi sağlayan C dili uygulaması."
## 📋 Proje Tanımı
Bu çalışma, Linux tabanlı sistemlerdeki `/var/log/syslog` dosyalarını okuyarak her bir log kaydını **Çift Yönlü Bağlı Liste** düğümlerine aktaran bir sistem programlama uygulamasıdır. 

**Temel Özellikler:**
* **Veri Yapısı:** İleri ve geri yönde hızlı tarama imkanı sunan Doubly Linked List.
* **Bellek Yönetimi:** `malloc` ve `free` fonksiyonları ile dinamik ve güvenli bellek kullanımı.
* **Analiz:** Sistem günlüklerinin yapısal bir formatta terminale aktarılması.
* Bileşen	Açıklama
Dil:	C (ISO C99)
Veri Yapısı:	Doubly Linked List (Çift Yönlü Bağlı Liste)
İşletim Sistemi:	Linux / Unix (macOS)
Derleyici:	GCC / Clang
