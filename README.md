# BLM203-38-Marathon-MergeSort
BLM203-38 Maraton sonuç listesinde kararlı sıralama (Top-Down ve Bottom-Up Merge Sort)
# BLM203-38 — Maraton Sonuç Listesinde Kararlı Sıralama (Merge Sort)

Bu proje, **İstanbul Gedik Üniversitesi BLM203 – Veri Yapıları ve Algoritma Analizi** dersi kapsamında geliştirilmiştir.

## Problem ve Amaç
Bir maraton organizasyonunda koşucular bitiş süresine göre sıralanır. Aynı saniyede yarışı tamamlayan koşucuların kayıt numarası (başlangıç) sırasını koruması gerektiği için sıralama algoritmasının **kararlı (stable)** olması zorunludur. Bu projede:
- **Top-Down (Özyinelemeli) Merge Sort**
- **Bottom-Up (İteratif) Merge Sort**

algoritmaları C++ ile geliştirilmiş, kararlılıkları test edilmiş ve farklı veri boyutlarında performansları (süre, birleştirme sayısı, çağrı derinliği ve ek bellek) karşılaştırılmıştır.

## Proje Yapısı
- `main.cpp`: Algoritmalar, sentetik veri üretici, test senaryoları ve performans ölçüm modülü.
- `README.md`: Kurulum, kullanım ve proje açıklamaları.

## Derleme ve Çalıştırma
```bash
g++ -O2 -std=c++17 main.cpp -o marathon_sort
./marathon_sort
```
