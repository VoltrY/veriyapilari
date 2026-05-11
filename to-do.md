Aşağıdaki metni direkt `PROJECT_PROMPT.md` gibi kaydedip Codex’e verebilirsin. İçinde hem proje mantığı hem dosya yapısı hem de kodun nasıl yazılacağı var. Codex’e şunu verince senden istediğimiz C projesini üretmesi lazım.

````md
# Kurye Yönetimi ve Öncelikli Teslimat Takip Sistemi

Bu proje BMT210 Veri Yapıları dersi dönem projesi için C dilinde geliştirilecektir. Projenin amacı yalnızca çalışan bir kurye uygulaması yapmak değildir. Asıl amaç, gerçek hayattaki bir kurye/teslimat problemini veri yapılarıyla modellemek, hangi veri yapısının nerede mantıklı olduğunu göstermek, bazı alternatif veri yapılarını karşılaştırmak ve neden bazılarını ana sistemde kullanmadığımızı açıklayabilecek bir kod altyapısı oluşturmaktır.

Proje konusu:

**Kurye Yönetimi ve Öncelikli Teslimat Takip Sistemi**

Sistem; kuryeleri, teslimatları, teslimat önceliklerini, teslimat atamalarını, işlem geri alma mantığını, kurye teslimat geçmişini ve bölgeler arası bağlantıları yönetmelidir.

Bu proje C dilinde yazılacaktır. Kodlar basit, okunabilir, öğrenci projesi seviyesine uygun ve açıklama satırlarıyla desteklenmiş olmalıdır. Hazır veri yapısı kütüphaneleri kullanılmamalıdır. Stack, Queue, Heap, Linked List ve Graph yapıları manuel olarak kodlanmalıdır.

## 1. Projenin Ana Fikri

Bir kurye sisteminde teslimatlar sisteme girer. Her teslimatın aciliyeti, mesafesi ve paket türü vardır. Sistem bu bilgilerden bir **öncelik puanı** hesaplar. Teslimatlar geliş sırasına göre değil, bu öncelik puanına göre kuryelere atanmalıdır.

Örneğin sağlık paketi, yemek teslimatı veya aciliyeti yüksek bir teslimat daha önde değerlendirilmelidir. Bu yüzden sistemin ana veri yapısı **Max Heap** olacaktır. Çünkü Max Heap, en yüksek öncelik puanına sahip teslimatı verimli şekilde bulmak için uygundur.

Ancak karşılaştırma için normal Queue ve Array tabanlı lineer arama da kodda bulunmalıdır. Böylece raporda şu açıklanabilir:

- Queue ilk gelen teslimatı seçer ama acil teslimatı öne alamaz.
- Array ile en yüksek öncelikli teslimat bulunabilir ama her seferinde tüm dizi gezilir.
- Max Heap ise öncelikli teslimat seçimi için daha uygun bir yapıdır.

## 2. Kullanılacak Veri Yapıları

Projede şu veri yapıları kullanılacaktır:

### 2.1 Array

Kuryelerin ve tüm teslimat kayıtlarının genel olarak tutulması için kullanılacaktır.

Kullanım amacı:

- Kuryeleri saklamak
- Tüm teslimatları saklamak
- Listeleme ve basit arama işlemlerinde kullanmak

### 2.2 Queue

Teslimatları geliş sırasına göre tutmak için kullanılacaktır.

Ancak ana atama mekanizması Queue olmayacaktır. Queue sadece karşılaştırma için kullanılacaktır.

Queue mantığı:

- İlk giren ilk çıkar.
- Teslimatın aciliyetini dikkate almaz.
- Bu yüzden kurye atama sisteminde tek başına yeterli değildir.

### 2.3 Max Heap

Projenin ana veri yapısıdır.

Bekleyen teslimatlar Max Heap içinde tutulacaktır. Heap sıralaması teslimatın `oncelikPuani` değerine göre yapılacaktır.

Kullanım amacı:

- En yüksek öncelikli teslimatı hızlıca bulmak
- Kuryeye atanacak en önemli teslimatı seçmek
- Queue ve Array yaklaşımıyla performans karşılaştırması yapmak

### 2.4 Stack

Son yapılan işlemleri geri almak için kullanılacaktır.

Örneğin:

- Yanlış teslimat atandıysa geri alınabilmeli.
- Yanlış durum güncellemesi yapıldıysa geri alınabilmeli.

Stack, son giren ilk çıkar mantığıyla çalışacaktır.

### 2.5 Linked List

Her kuryenin tamamladığı teslimat geçmişi Linked List ile tutulacaktır.

Örneğin bir kurye 3 teslimat tamamladıysa:

Teslimat 12 -> Teslimat 18 -> Teslimat 21

Bu geçmiş bağlı liste şeklinde tutulacaktır.

### 2.6 Graph

Bölgeler arası bağlantılar Graph ile temsil edilecektir.

Örneğin:

- Kızılay
- Sıhhiye
- Ulus
- Bahçelievler
- Emek
- Çankaya

Bu bölgeler arası bağlantılar Graph olarak tutulmalıdır.

### 2.7 BFS ve DFS

Graph üzerinde BFS ve DFS algoritmaları çalıştırılmalıdır.

BFS:

- Bir bölgeden başlayarak yakın komşulardan uzağa doğru gezer.

DFS:

- Bir bölgeden başlayıp derine doğru ilerleyerek grafı gezer.

Bu bölüm rota optimizasyonu gibi aşırı karmaşık olmak zorunda değildir. Ama bölgeler arası bağlantıların veri yapısı olarak Graph ile modellendiğini göstermelidir.

## 3. Özellikle Kullanılmayacak veya Sınırlı Kullanılacak Yapılar

Bazı veri yapıları ana sistemde kullanılmayacaktır. Bunun sebebi bilinmediği için değil, problem için gereksiz veya daha az uygun olduğu içindir.

Kodda mümkünse küçük yorumlar veya testlerle bu durum gösterilebilir.

### 3.1 Dairesel Bağlı Liste

Kuryeleri sırayla döndürmek için kullanılabilirdi. Ancak bu sistemde ana karar “hangi kurye sırada?” değil, “hangi teslimat daha öncelikli?” sorusudur. Bu yüzden ana sistemde kullanılmayacaktır.

### 3.2 Çift Bağlı Liste

Teslimat geçmişinde ileri-geri gezinmek için kullanılabilirdi. Ancak sistemde teslimat geçmişini genellikle baştan sona listelemek yeterlidir. Bu yüzden tek bağlı liste yeterli kabul edilmiştir.

### 3.3 Queue

Queue kodlanacaktır ama ana atama sistemi olarak kullanılmayacaktır. Çünkü FIFO yapısı acil teslimatları öne alamaz.

### 3.4 Array ile Öncelikli Seçim

Array içinde tüm teslimatları gezip en yüksek öncelikli teslimatı bulmak mümkündür. Ancak her seçim işleminde tüm dizi gezileceği için büyük veride verimsizdir. Bu yüzden ana sistemde Max Heap tercih edilecektir.

## 4. Dosya Yapısı

Proje ayrı dosyalar halinde yazılmalıdır. Dosya yapısı şu şekilde olsun:

```text
kurye_takip_sistemi/
│
├── main.c
├── models.h
│
├── heap.h
├── heap.c
│
├── queue.h
├── queue.c
│
├── stack.h
├── stack.c
│
├── linked_list.h
├── linked_list.c
│
├── graph.h
├── graph.c
│
├── system.h
├── system.c
│
├── performance.h
├── performance.c
│
└── README.md
````

## 5. models.h

Bu dosyada ortak struct tanımları bulunmalıdır.

Aşağıdaki struct’lar kullanılmalıdır:

```c
#ifndef MODELS_H
#define MODELS_H

#define MAX_KURYE 50
#define MAX_TESLIMAT 1000
#define MAX_BOLGE 10
#define MAX_AD 50
#define MAX_ADRES 100

typedef struct {
    int id;
    char ad[MAX_AD];
    char bolge[MAX_AD];
    int musait;             // 1 = müsait, 0 = meşgul
    int aktifTeslimatId;    // aktif teslimat yoksa -1
} Kurye;

typedef struct {
    int id;
    char musteriAdi[MAX_AD];
    char adres[MAX_ADRES];
    char bolge[MAX_AD];

    int aciliyet;           // 1-5 arası
    int mesafe;             // km veya varsayımsal mesafe değeri
    int paketTuru;          // 1 normal, 2 yemek, 3 sağlık, 4 evrak

    int oncelikPuani;

    int durum;              // 0 bekliyor, 1 atandı, 2 teslim edildi, 3 iptal
    int atanmisKuryeId;     // atanmamışsa -1
} Teslimat;

typedef struct {
    char aciklama[100];
    int teslimatId;
    int kuryeId;
    int eskiDurum;
    int yeniDurum;
} Islem;

#endif
```

## 6. Öncelik Puanı Hesaplama

Teslimat eklenirken sistem otomatik olarak öncelik puanı hesaplamalıdır.

Fonksiyon:

```c
int oncelikPuaniHesapla(int aciliyet, int mesafe, int paketTuru);
```

Mantık:

```c
int oncelikPuaniHesapla(int aciliyet, int mesafe, int paketTuru) {
    int paketPuani = 0;

    if (paketTuru == 1) {
        paketPuani = 10;      // normal
    } else if (paketTuru == 2) {
        paketPuani = 25;      // yemek
    } else if (paketTuru == 3) {
        paketPuani = 40;      // sağlık
    } else if (paketTuru == 4) {
        paketPuani = 20;      // evrak
    }

    return aciliyet * 50 + paketPuani - mesafe;
}
```

Yorum:

* Aciliyet arttıkça öncelik artar.
* Sağlık ve yemek gibi zamana duyarlı paketlerde ek puan verilir.
* Mesafe arttıkça puan biraz düşürülür.
* Böylece sistem sadece aciliyete değil, operasyonel uygunluğa da bakar.

## 7. heap.h ve heap.c

Max Heap teslimatları öncelik puanına göre tutmalıdır.

Heap dizisi `Teslimat` tipinde olabilir.

Gerekli fonksiyonlar:

```c
void heapBaslat();
int heapBosMu();
int heapDoluMu();
void heapEkle(Teslimat teslimat);
Teslimat heaptenCikar();
Teslimat heapTepe();
void heapYazdir();
```

Heap kuralları:

* En yüksek `oncelikPuani` değerine sahip teslimat kökte olmalıdır.
* `heapEkle` işleminden sonra yukarı taşıma yapılmalıdır.
* `heaptenCikar` işleminden sonra aşağı indirme yapılmalıdır.
* Heap boşken çıkarma yapılırsa hata mesajı verilmelidir.

## 8. queue.h ve queue.c

Queue teslimatları geliş sırasına göre tutacaktır.

Gerekli fonksiyonlar:

```c
void queueBaslat();
int queueBosMu();
int queueDoluMu();
void enqueue(Teslimat teslimat);
Teslimat dequeue();
Teslimat queueIlkEleman();
void queueYazdir();
```

Queue ana atama için kullanılmayacaktır. Kullanıcı menüsünde sadece “Queue’ya göre sıradaki teslimatı göster” seçeneğinde kullanılacaktır.

Bu sayede kullanıcı Queue ile Heap arasındaki farkı görebilecektir.

## 9. stack.h ve stack.c

Stack son işlemleri tutacaktır.

Gerekli fonksiyonlar:

```c
void stackBaslat();
int stackBosMu();
int stackDoluMu();
void push(Islem islem);
Islem pop();
Islem peek();
void stackYazdir();
```

Stack kullanım örnekleri:

* Teslimat atama işlemi yapıldığında stack’e işlem kaydedilmelidir.
* Teslimat durumu değiştirildiğinde stack’e işlem kaydedilmelidir.
* Son işlem geri alınırken stack’ten son işlem çekilmelidir.

## 10. linked_list.h ve linked_list.c

Her kuryenin teslimat geçmişi Linked List ile tutulacaktır.

Node yapısı:

```c
typedef struct GecmisNode {
    Teslimat teslimat;
    struct GecmisNode* next;
} GecmisNode;
```

Gerekli fonksiyonlar:

```c
GecmisNode* nodeOlustur(Teslimat teslimat);
void gecmiseEkle(GecmisNode** head, Teslimat teslimat);
void gecmisiYazdir(GecmisNode* head);
void gecmisiTemizle(GecmisNode* head);
```

Her kurye için ayrı geçmiş tutulmalıdır. Bunun için `system.c` içinde her kurye ile ilişkili bir `GecmisNode*` dizisi tutulabilir:

```c
GecmisNode* kuryeGecmisleri[MAX_KURYE];
```

## 11. graph.h ve graph.c

Graph, bölgeler arası bağlantıları göstermek için kullanılacaktır.

Basitlik için adjacency matrix kullanılabilir.

Bölgeler:

```text
0 - Kizilay
1 - Sihhiye
2 - Ulus
3 - Bahcelievler
4 - Emek
5 - Cankaya
```

Graph fonksiyonları:

```c
void graphBaslat();
void kenarEkle(int kaynak, int hedef);
void graphYazdir();
void BFS(int baslangic);
void DFS(int baslangic);
```

DFS için yardımcı recursive fonksiyon kullanılabilir:

```c
void DFSRecursive(int dugum, int ziyaretEdildi[]);
```

Graph yönsüz olabilir. Yani `kenarEkle(0, 1)` çağrıldığında hem `graph[0][1] = 1` hem de `graph[1][0] = 1` yapılmalıdır.

## 12. system.h ve system.c

Bu dosya ana kurye sistemi işlemlerini tutmalıdır.

Global diziler:

```c
Kurye kuryeler[MAX_KURYE];
Teslimat teslimatlar[MAX_TESLIMAT];

int kuryeSayisi;
int teslimatSayisi;
```

Gerekli fonksiyonlar:

```c
void sistemiBaslat();

void kuryeEkle();
void kuryeleriListele();

void teslimatEkle();
void teslimatlariListele();
void bekleyenTeslimatlariListele();

int teslimatAraIndex(int teslimatId);
int kuryeAraIndex(int kuryeId);

void queueSiradakiTeslimatiGoster();
void heapOncelikliTeslimatiGoster();

void oncelikliTeslimatiKuryeyeAta();
void teslimatiTeslimEdildiYap();

void kuryeGecmisiniGoster();

void sonIslemiGeriAl();
```

### 12.1 Teslimat Ekleme Mantığı

Teslimat eklenirken:

1. Kullanıcıdan teslimat bilgileri alınır.
2. Öncelik puanı hesaplanır.
3. Teslimat genel teslimat dizisine eklenir.
4. Teslimat Queue’ya eklenir.
5. Teslimat Max Heap’e eklenir.

Teslimatın başlangıç durumu:

```c
durum = 0;
atanmisKuryeId = -1;
```

### 12.2 Kurye Ekleme Mantığı

Kurye eklenirken:

1. Kurye ID alınır.
2. Kurye adı alınır.
3. Kurye bölgesi alınır.
4. `musait = 1` yapılır.
5. `aktifTeslimatId = -1` yapılır.

### 12.3 Öncelikli Teslimatı Kuryeye Atama

Bu işlemde Heap kullanılmalıdır.

Mantık:

1. Heap boş mu kontrol edilir.
2. Müsait kurye aranır.
3. Müsait kurye yoksa hata mesajı verilir.
4. Heap’ten en yüksek öncelikli teslimat çıkarılır.
5. Teslimat durumu `1 = atandı` yapılır.
6. Teslimatın `atanmisKuryeId` alanı güncellenir.
7. Kurye `musait = 0` yapılır.
8. Kurye `aktifTeslimatId` güncellenir.
9. İşlem Stack’e kaydedilir.

Burada dikkat:

Heap’ten çıkarılan teslimatın ana teslimat dizisindeki karşılığı da güncellenmelidir.

### 12.4 Teslimatı Teslim Edildi Yapma

Mantık:

1. Kullanıcı teslimat ID girer.
2. Teslimat bulunur.
3. Teslimat atanmışsa ve henüz teslim edilmemişse durumu `2 = teslim edildi` yapılır.
4. Atanan kurye bulunur.
5. Kurye tekrar müsait yapılır.
6. Kuryenin aktif teslimatı `-1` yapılır.
7. Teslimat kuryenin Linked List geçmişine eklenir.
8. İşlem Stack’e kaydedilir.

### 12.5 Son İşlemi Geri Alma

Stack’ten son işlem çekilir.

Basit geri alma yeterlidir:

* Eğer son işlem teslimat atama ise teslimat tekrar bekliyor yapılır, kurye müsait yapılır.
* Eğer son işlem teslim edildi yapma ise teslimat tekrar atanmış durumuna döndürülebilir.

Geri alma işlemi basit tutulmalıdır. Ama stack mantığı açıkça gösterilmelidir.

## 13. performance.h ve performance.c

Bu dosyada performans karşılaştırmaları yapılmalıdır.

Amaç:

* Queue, Array ve Heap yaklaşımlarını karşılaştırmak.
* Neden Max Heap’in ana sistem için seçildiğini göstermek.

Fonksiyonlar:

```c
void performansTestiCalistir();
```

Test mantığı:

1. Rastgele teslimatlar üret.
2. 100, 1000 ve 5000 eleman için test çalıştır.
3. Array ile en yüksek öncelikli teslimatı bulma süresini ölç.
4. Heap ile en yüksek öncelikli teslimatı alma süresini ölç.
5. Queue ile ilk teslimatı alma süresini ölç.
6. Sonuçları ekrana yazdır.

C’de süre ölçümü için `clock()` kullanılabilir.

Örnek çıktı:

```text
Veri Sayisi: 100
Array Lineer Arama Suresi: ...
Heap Extract Max Suresi: ...
Queue Dequeue Suresi: ...

Yorum:
Queue hızlıdır fakat önceliği dikkate almaz.
Array doğru sonucu bulur fakat tüm diziyi gezer.
Heap öncelikli seçim için daha uygundur.
```

Performans testleri akademik olarak kesin benchmark olmak zorunda değildir. Ama veri yapısı seçimini açıklayacak şekilde çalışmalıdır.

## 14. main.c

Ana menü burada olmalıdır.

Menü:

```text
1. Kurye ekle
2. Kuryeleri listele
3. Teslimat ekle
4. Tüm teslimatları listele
5. Bekleyen teslimatları listele
6. Queue'ya göre sıradaki teslimatı göster
7. Heap'e göre en öncelikli teslimatı göster
8. En öncelikli teslimatı kuryeye ata
9. Teslimatı teslim edildi olarak işaretle
10. Kurye teslimat geçmişini göster
11. Son işlemi geri al
12. Bölge grafiğini göster
13. BFS çalıştır
14. DFS çalıştır
15. Performans testi çalıştır
0. Çıkış
```

Ana menü döngü şeklinde çalışmalıdır.

Kullanıcı `0` girene kadar program devam etmelidir.

## 15. README.md

README dosyasında şunlar yazmalıdır:

* Proje adı
* Proje amacı
* Kullanılan veri yapıları
* Dosya yapısı
* Nasıl derlenir?
* Nasıl çalıştırılır?
* Örnek kullanım akışı

Derleme komutu:

```bash
gcc main.c heap.c queue.c stack.c linked_list.c graph.c system.c performance.c -o kurye_sistemi
```

Çalıştırma:

```bash
./kurye_sistemi
```

Windows için:

```bash
kurye_sistemi.exe
```

## 16. Kodlama Tarzı

Kodlar öğrenci projesi gibi sade ve anlaşılır olmalıdır.

Kurallar:

* Fonksiyon isimleri Türkçe olabilir.
* Değişken isimleri anlaşılır olmalıdır.
* Gereksiz karmaşık algoritmalardan kaçınılmalıdır.
* Her veri yapısının başına kısa açıklama yorumu yazılmalıdır.
* Her önemli fonksiyonun ne yaptığı yorum satırıyla açıklanmalıdır.
* Kodda segmentation fault oluşmaması için sınır kontrolleri yapılmalıdır.
* Array taşması kontrol edilmelidir.
* Boş heap, boş queue, boş stack durumları kontrol edilmelidir.

## 17. Kodda Gösterilmesi Gereken Karşılaştırma Mantığı

Kod yalnızca Max Heap kullanıp geçmemelidir. Queue ve Array yaklaşımını da göstermelidir.

Özellikle şu üç fonksiyon bulunmalıdır:

```c
Teslimat arrayIleEnOncelikliBul(Teslimat arr[], int n);
Teslimat queueIlkEleman();
Teslimat heapTepe();
```

Bu sayede raporda şu anlatılabilir:

* Array en yüksek öncelikli teslimatı bulabilir ancak tüm kayıtları gezmek zorundadır.
* Queue en hızlı şekilde ilk teslimatı verir ancak bu teslimat en öncelikli teslimat olmayabilir.
* Heap en yüksek öncelikli teslimata daha uygun bir yapıyla ulaşır.

## 18. Örnek Senaryo

Program çalışınca örnek akış şöyle olabilmelidir:

1. Kurye ekle:

   * ID: 1
   * Ad: Ahmet
   * Bölge: Kizilay

2. Kurye ekle:

   * ID: 2
   * Ad: Mehmet
   * Bölge: Bahcelievler

3. Teslimat ekle:

   * ID: 101
   * Müşteri: Ali
   * Bölge: Ulus
   * Aciliyet: 2
   * Mesafe: 8
   * Paket türü: normal

4. Teslimat ekle:

   * ID: 102
   * Müşteri: Ayşe
   * Bölge: Cankaya
   * Aciliyet: 5
   * Mesafe: 4
   * Paket türü: sağlık

5. Queue’ya göre sıradaki teslimatı göster:

   * Teslimat 101 görünür.

6. Heap’e göre en öncelikli teslimatı göster:

   * Teslimat 102 görünür.

7. En öncelikli teslimatı kuryeye ata:

   * Teslimat 102 müsait kuryeye atanır.

Bu örnek, Queue ve Heap farkını açıkça göstermelidir.

## 19. Raporla Uyumlu Açıklama

Kodun mantığı raporda şu şekilde savunulabilecek durumda olmalıdır:

Bu projede kurye teslimatlarının yalnızca sisteme geliş sırasına göre değil, aciliyet, mesafe ve paket türü gibi kriterlere göre değerlendirilmesi amaçlanmıştır. Bu nedenle ana atama mekanizması olarak Max Heap kullanılmıştır. Queue yapısı da kodlanmış fakat ana sistemde tercih edilmemiştir; çünkü Queue ilk gelen ilk çıkar mantığıyla çalıştığı için acil teslimatları öne alamamaktadır. Array üzerinde lineer arama yöntemi de denenmiş, doğru teslimatı bulabilmesine rağmen her işlemde tüm teslimat listesini gezdiği için büyük veri kümelerinde daha maliyetli olduğu görülmüştür. Stack, işlem geri alma mekanizmasında; Linked List, kurye teslimat geçmişinde; Graph, BFS ve DFS ise bölge bağlantılarını modellemek için kullanılmıştır.

## 20. Beklenen Sonuç

Codex bu açıklamaya göre çalışan, modüler, C dilinde yazılmış bir proje üretmelidir.

Projede mutlaka şunlar bulunmalıdır:

* C dilinde ayrı dosyalı proje yapısı
* Manuel Max Heap implementasyonu
* Manuel Queue implementasyonu
* Manuel Stack implementasyonu
* Manuel Linked List implementasyonu
* Graph, BFS ve DFS implementasyonu
* Kurye ekleme
* Teslimat ekleme
* Teslimat listeleme
* Öncelikli teslimat gösterme
* Queue’ya göre sıradaki teslimatı gösterme
* En öncelikli teslimatı kuryeye atama
* Teslimatı teslim edildi yapma
* Kurye teslimat geçmişi gösterme
* Son işlemi geri alma
* Performans testi
* README.md
* Derleme komutu
* Açıklama satırları

Kod karmaşık olmamalıdır. Çalışabilirlik ve anlaşılabilirlik önceliklidir.

```

Bunu Codex’e aynen at. Özellikle “Queue’yu ana sistemde kullanma, karşılaştırma için kullan” kısmı önemli. Çünkü proje burada akıllı görünüyor: her şeyi kullanmak için kullanmıyor, doğru yerde doğru yapıyı seçiyor. Bu da hocanın PDF’te istediği veri yapısı seçimi ve performans karşılaştırması mantığıyla uyumlu. :contentReference[oaicite:0]{index=0}
```
