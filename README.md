# cpp-pid-drone

# IHA Irtifa Kontrolu — C++ PID Implementasyonu

Matlab'da tasarlanan PID kontrolorunun C++ ile implementasyonu.
Ayni algoritma, ayni sonuclar — farkli dil.

## Sonuclar

| Metrik | Matlab | C++ |
|--------|--------|-----|
| Asim | %9.13 | %9.13 |
| Oturma suresi | 0.95s | 0.90s |

## Ozellikler

- Object-oriented PID sinifi
- Drone dinamik modeli (1D)
- CSV cikti (sonuclar.csv)
- Parametrik tasarim — Kp, Ki, Kd kolayca degistirilebilir

## Derleme ve Calistirma

```bash
g++ -o pid pid_kontrolor.cpp
./pid.exe
```

## Teknolojiler
- C++
- PID kontrol teorisi
- IHA dinamik modelleme

## Yazar
Esra — Sakarya Universitesi, Bilgisayar Muhendisligi & Elektrik-Elektronik Muhendisligi
