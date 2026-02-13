# FreeRTOS PC Simulator: Multi-Level Priority Scheduler

## Proje Hakkında
Bu çalışma, Sakarya Üniversitesi İşletim Sistemleri dersi kapsamında, FreeRTOS çekirdeği üzerinde özel bir planlama (scheduling) algoritması geliştirmek amacıyla hazırlanmıştır. Sistem, dinamik olarak gelen görevleri önceliklerine göre farklı kuyruklarda yönetir.

## Teknik Özellikler
- **Dinamik Kuyruk Yönetimi:** 4 farklı öncelik seviyesi için dinamik bellek tahsisli FIFO kuyruklar.
- **ANSI Renklendirme:** Terminal çıktılarında proses takibini kolaylaştıran 12 renkli çıktı sistemi.
- **Zaman Aşımı (Timeout):** 20 saniye boyunca işlem göremeyen alt öncelikli işlerin otomatik sonlandırılması.

## Dosya Yapısı
- `src/`: Projenin kaynak kodları (.c ve .h dosyaları).
- `FreeRTOS/`: Çekirdek kütüphane dosyaları ve POSIX portu.
- `Makefile`: Projenin Linux/WSL ortamında derleme talimatları.

## Kurulum ve Çalıştırma
Proje Linux tabanlı bir sistem (veya Windows WSL - Ubuntu) gerektirir.

1. Bağımlılıkları Kurun:
   `sudo apt update && sudo apt install build-essential -y`
2. Derleyin:
   `make`
3. Çalıştırın:
   `./freertos_sim`

## Katkıda Bulunanlar
- Engin Kaan TUNCAY  - B211210353 - 1.C
- Abdullah Sait AVCI - G231210035 - 1.C