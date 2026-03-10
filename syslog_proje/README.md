# Linux Syslog Bilgilerinin Baðlý Liste ile Gösterilmesi

Bu proje, Linux iþletim sistemindeki sistem günlüklerini (syslog) anlamak ve bu verileri iþlemek için **Baðlý Liste (Linked List)** veri yapýsýný kullanarak geliþtirilmiþtir.

## Teknik Sorular ve Cevaplar

### 1. Syslog Mekanizmasý Nedir?
Syslog, Linux sistemlerinde kernel, servisler ve uygulamalar tarafýndan üretilen log mesajlarýný standart bir þekilde toplayan ve saklayan bir mekanizmadýr. Genellikle `/var/log/syslog` dosyasýnda tutulur.

### 2. Baðlý Liste ile Bu Günlükler Nasýl Tutulur?
Her bir log satýrý, bellekte bir **düðüm (node)** olarak saklanýr. Bu düðümler, bir sonraki log satýrýnýn adresini tutan bir iþaretçi (pointer) aracýlýðýyla birbirine baðlanýr.

### 3. Hangi Baðlý Liste Türü Seçildi ve Neden?
Bu projede **Tek Yönlü Baðlý Liste (Singly Linked List)** kullanýlmýþtýr. 
**Tercih Sebebi:** Log kayýtlarýnýn sayýsý önceden bilinmediði için dinamik bir yapýya ihtiyaç vardýr. Baðlý liste, bellekten çalýþma anýnda yer ayýrarak (malloc) verimli bir kullaným saðlar. Dizilerdeki gibi boyut sýnýrý yoktur.

## Uygulamanýn Çalýþtýrýlmasý
1. Derlemek için: `gcc main.c -o syslog_app`
2. Çalýþtýrmak için: `sudo ./syslog_app`

## Geliþtirici Bilgileri
- **GitHub:** byolcu58