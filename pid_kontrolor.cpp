#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>

// PID Kontrolor sinifi
class PIDKontrolör {
private:
    double Kp, Ki, Kd;
    double integral;
    double prev_hata;

public:
    PIDKontrolör(double kp, double ki, double kd) {
        Kp = kp; Ki = ki; Kd = kd;
        integral = 0.0;
        prev_hata = 0.0;
    }

    double hesapla(double hedef, double mevcut, double dt) {
        double hata = hedef - mevcut;
        integral += hata * dt;
        double turev = (hata - prev_hata) / dt;
        prev_hata = hata;
        return Kp*hata + Ki*integral + Kd*turev;
    }

    void sifirla() {
        integral = 0.0;
        prev_hata = 0.0;
    }
};

// Drone dinamigi (basit 1D model)
struct Drone {
    double irtifa = 0.0;
    double hiz    = 0.0;
    double ktle   = 1.0;
    double surukle = 0.4;

    void guncelle(double u, double dt) {
        double ivme = (u - surukle*hiz) / ktle;
        hiz    += ivme * dt;
        irtifa += hiz * dt;
        if (irtifa < 0) { irtifa = 0; hiz = 0; }
    }
};

int main() {
    // Parametreler
    double Kp = 1.5, Ki = 0.2, Kd = 2.0;
    double hedef = 10.0;  // metre
    double dt    = 0.05;
    double sure  = 10.0;

    PIDKontrolör pid(Kp, Ki, Kd);
    Drone drone;

    // Veri kaydi icin
    std::ofstream dosya("sonuclar.csv");
    dosya << "zaman,irtifa,hata\n";

    double maks_irtifa = 0.0;
    int oturma_adimi  = -1;

    int adim = (int)(sure / dt);
    for (int i = 0; i < adim; i++) {
        double t    = i * dt;
        double u    = pid.hesapla(hedef, drone.irtifa, dt);
        drone.guncelle(u, dt);

        double hata = hedef - drone.irtifa;
        dosya << t << "," << drone.irtifa << "," << hata << "\n";

        if (drone.irtifa > maks_irtifa) maks_irtifa = drone.irtifa;
        if (oturma_adimi < 0 && std::abs(hata) < 0.5)
            oturma_adimi = i;
    }

    dosya.close();

    // Sonuclar
    double asim = std::max(0.0, (maks_irtifa - hedef) / hedef * 100.0);
    std::cout << "=== IHA PID Kontroloru ===" << std::endl;
    std::cout << "Kp=" << Kp << "  Ki=" << Ki << "  Kd=" << Kd << std::endl;
    std::cout << "Asim: " << asim << "%" << std::endl;
    if (oturma_adimi >= 0)
        std::cout << "Oturma suresi: " << oturma_adimi*dt << "s" << std::endl;
    std::cout << "Sonuclar sonuclar.csv dosyasina yazildi." << std::endl;

    return 0;
}