# Kurye Yonetimi ve Oncelikli Teslimat Takip Sistemi

Bu proje BMT210 Veri Yapilari dersi icin C dilinde hazirlanmis moduler bir kurye takip sistemidir. Amac, teslimatlari sadece gelis sirasina gore degil; aciliyet, mesafe ve paket turune gore hesaplanan oncelik puaniyla yonetmektir.

Ana menu restoran/kargo mudurunun kullanacagi sade operasyon ekrani gibi tasarlanmistir. Queue, Heap, BFS ve DFS gibi teknik basliklar ana menude gosterilmez. Bu teknik islemler ve veri yapisi karsilastirmalari `Deneysel veri yapisi islemleri` alt menusunde toplanmistir.

## Kullanilan veri yapilari

- Array: Kuryeler ve tum teslimat kayitlari tutulur.
- Queue: Teslimatlar gelis sirasina gore saklanir ve FIFO karsilastirmasi icin kullanilir; ana atama mekanizmasi degildir.
- Max Heap: Bekleyen teslimatlar oncelik puanina gore tutulur. Ana atama mekanizmasidir.
- Stack: Son islemleri geri almak icin kullanilir.
- Linked List: Her kuryenin teslimat gecmisi tutulur.
- Graph: Bolgeler arasi baglantilar adjacency matrix ile modellenir.
- BFS ve DFS: Bolge grafigi uzerinde gezinti yapmak icin kullanilir.

## Menu yapisi

Ana menu operasyonel kullanim icindir:

```text
===== KURYE TESLIMAT YONETIM SISTEMI =====
1. Kurye ekle
2. Kuryeleri listele
3. Teslimat ekle
4. Tum teslimatlari listele
5. Bekleyen teslimatlari listele
6. Teslimat ara
7. Siradaki teslimati kuryeye ata
8. Teslimati tamamla
9. Teslimati iptal et
10. Kurye teslimat gecmisini goster
11. Son islemi geri al
12. Deneysel veri yapisi islemleri
0. Cikis
```

`Siradaki teslimati kuryeye ata` secenegi kullaniciya sade gorunur, fakat arka planda teslimat secimi Max Heap ile yapilir. Sistem once en yuksek oncelikli teslimati secer, sonra teslimat bolgesiyle ayni bolgede musait kurye varsa onu atar. Ayni bolgede musait kurye yoksa herhangi bir musait kurye atanabilir.

Ana menu operasyonel kullanici icindir. Teslimat arama, tum teslimatlari listeleme, teslimati tamamlama ve teslimati iptal etme gibi gunluk islemler burada yer alir.

Deneysel menu veri yapisi analizi icindir:

```text
===== DENEYSEL VERI YAPISI ISLEMLERI =====
1. Queue mantigina gore siradaki teslimati goster
2. Heap mantigina gore en oncelikli teslimati goster
3. Array ile en oncelikli teslimati lineer arama ile bul
4. Bolge grafigini goster
5. BFS calistir
6. DFS calistir
7. Performans testi calistir
8. Deneysel veri seti yukle
9. Deneysel veri seti durumunu goster
0. Ana menuye don
```

Deneysel menu veri yapisi karsilastirmalari icindir. Queue FIFO mantigini gosterir, Max Heap gercek teslimat atamasinda kullanilir, Array lineer arama ise ayni problemin alternatif cozum maliyetini gostermek icin kullanilir.

## Bolge mantigi

Kurye bolgesi, kuryenin su anda bulundugu veya agirlikli calistigi bolge anlamina gelir. Teslimat bolgesi ise teslimatin hedef bolgesidir. Kurye sadece kendi bolgesindeki teslimatlara bakar gibi kati bir kural yoktur. Bolge, atamada tercih bilgisi olarak kullanilir ve Graph/BFS/DFS ile deneysel analiz tarafinda modellenir.

## Deneysel veri seti

Proje, kullanicinin girdigi dataset dosyasindan cok sayida kurye ve teslimat kaydi okuyabilir. `dataset.txt` kucuk ornek veri setidir; `dataset_buyuk.txt` 50 kurye ve 3000 teslimat icerir. Bu ozellik ana menude degil, deneysel veri yapisi islemleri menusundedir. Amac, ayni veri seti uzerinde Queue, Max Heap ve Array lineer arama yaklasimlarini karsilastirmaktir.

Dosya formati iki bolumden olusur:

```text
[KURYELER]
1;Ahmet;Kizilay
2;Mehmet;Cankaya
3;Ayse;Sihhiye
[TESLIMATLAR]
101;Furkan;Kizilay Mah.;Kizilay;1;20;1
102;Yigit;Sihhiye Cad.;Sihhiye;5;3;3
103;Ali;Cankaya Sok.;Cankaya;4;8;2
```

Kurye formati:

```text
id;ad;bolge
```

Teslimat formati:

```text
id;musteriAdi;adres;bolge;aciliyet;mesafe;paketTuru
```

Dosyadan okunan kuryeler musait olarak eklenir ve aktif teslimatlari `-1` olur. Dosyadan okunan teslimatlar icin oncelik puani hesaplanir, durum `bekliyor` yapilir, teslimat ana diziye, Queue yapisina ve Max Heap yapisina eklenir. Ayni ID'ye sahip kayitlar tekrar eklenmez.

Dataset yukleme ile kucuk veri uzerinde fonksiyon kontrolu, buyuk veri uzerinde performans ve veri yapisi davranisi testi yapilabilir.

`Deneysel veri seti durumunu goster` secenegi toplam kurye sayisini, toplam teslimat sayisini, bekleyen/atanmis/teslim edilmis teslimat sayilarini, Heap ve Queue durumunu ekrana yazar.

Performans testi calistirildiginda sistemde yuklenmis teslimat varsa once mevcut veri seti uzerinde Queue, Heap ve Array sonucu gosterilir. Ardindan 100, 1000 ve 5000 kayitlik sentetik testler calistirilir.

Buyuk veri icin teslimat listeleme guvenli hale getirilmistir. Teslimat sayisi 100'den fazlaysa program ilk 50 kaydin mi yoksa tum kayitlarin mi listelenecegini sorar.

## Dosya yapisi

```text
kurye_takip_sistemi/
├── main.c
├── models.h
├── heap.h
├── heap.c
├── queue.h
├── queue.c
├── stack.h
├── stack.c
├── linked_list.h
├── linked_list.c
├── graph.h
├── graph.c
├── system.h
├── system.c
├── performance.h
├── performance.c
├── dataset.h
├── dataset.c
├── dataset.txt
├── dataset_buyuk.txt
└── README.md
```

## Derleme

```bash
gcc -Wall -Wextra -std=c11 main.c heap.c queue.c stack.c linked_list.c graph.c system.c performance.c dataset.c -o kurye_sistemi
```

## Calistirma

```bash
./kurye_sistemi
```

Windows icin:

```bash
kurye_sistemi.exe
```

## Ornek kullanim akisi

1. Kurye ekle: `1`, ID `1`, ad `Ahmet`, bolge `Kizilay`
2. Kurye ekle: `1`, ID `2`, ad `Mehmet`, bolge `Bahcelievler`
3. Teslimat ekle: ID `101`, musteri `Ali`, bolge `Ulus`, aciliyet `2`, mesafe `8`, paket turu `1`
4. Teslimat ekle: ID `102`, musteri `Ayse`, bolge `Cankaya`, aciliyet `5`, mesafe `4`, paket turu `3`
5. Ana menuden `Teslimat ara` ile ID `102` aranabilir.
6. Ana menuden `Siradaki teslimati kuryeye ata` secilir: sistem arka planda Heap ile teslimat `102` kaydini secer.
7. Gerekirse `Teslimati iptal et` secenegiyle bekleyen veya atanmis teslimat iptal edilebilir.
8. Deneysel menuden Queue secenegi acilirsa ilk bekleyen FIFO teslimat gorunur.
9. Deneysel menuden Heap secenegi acilirsa en oncelikli bekleyen teslimat gorunur.

## Karsilastirma mantigi

Queue FIFO mantigiyla hizli calisir fakat acil teslimatlari one alamaz. Deneysel menude Queue, sisteme eklenen ilk bekleyen teslimati gosterir ve oncelik siralamasi yapmaz. Array ile en oncelikli teslimat bulunabilir ancak her secimde tum dizi gezilir. Max Heap, en yuksek oncelikli teslimati verimli sekilde bulmak icin ana sistemde tercih edilmistir.
