// Simulador de faros y señalización.
//
// Modela el carácter de destellos de un faro (destellos por periodo) y su
// alcance: el alcance geográfico aproximado
//   2.08 * (sqrt(altura del faro) + sqrt(altura del observador))  millas
// con alturas en metros, limitado por el alcance luminoso nominal.
// Uso: ./app           demo
//      ./app --test    pruebas
#include <cmath>
#include <cstring>
#include <iostream>
#include <string>

struct Faro {
    std::string nombre;
    double altura_m;
    double alcance_luminoso_millas;
    int destellos;          // destellos por periodo
    double periodo_s;       // duración del ciclo completo
    double duracion_destello_s;
};

double alcance_geografico_millas(double altura_faro_m, double altura_obs_m) {
    return 2.08 * (std::sqrt(altura_faro_m) + std::sqrt(altura_obs_m));
}

double alcance_efectivo_millas(const Faro& f, double altura_obs_m) {
    double geografico = alcance_geografico_millas(f.altura_m, altura_obs_m);
    return std::min(f.alcance_luminoso_millas, geografico);
}

// ¿Está el faro encendido en el instante t (segundos desde el inicio)?
bool encendido_en(const Faro& f, double t) {
    double en_ciclo = std::fmod(t, f.periodo_s);
    if (en_ciclo < 0) en_ciclo += f.periodo_s;
    // Los destellos se reparten al principio del ciclo, separados por
    // una pausa igual a la duración del destello.
    double paso = f.duracion_destello_s * 2;
    for (int i = 0; i < f.destellos; i++) {
        double inicio = i * paso;
        if (en_ciclo >= inicio && en_ciclo < inicio + f.duracion_destello_s)
            return true;
    }
    return false;
}

std::string caracter(const Faro& f) {
    return "Fl(" + std::to_string(f.destellos) + ") " +
           std::to_string((int)f.periodo_s) + "s";
}

int pruebas() {
    Faro faro{"Faro del Morro (ejemplo)", 36, 20, 2, 10, 0.5};
    int fallos = 0;
    auto check = [&](bool ok, const char* que) {
        std::cout << (ok ? "OK   " : "FALLO") << " " << que << "\n";
        if (!ok) fallos++;
    };
    // 2.08*(sqrt(36)+sqrt(9)) = 2.08*9 = 18.72
    check(std::abs(alcance_geografico_millas(36, 9) - 18.72) < 1e-9,
          "alcance geografico 36m/9m = 18.72 millas");
    check(std::abs(alcance_efectivo_millas(faro, 9) - 18.72) < 1e-9,
          "el alcance efectivo lo limita el horizonte, no la luz");
    Faro debil{"Faro debil", 100, 5, 1, 5, 0.5};
    check(alcance_efectivo_millas(debil, 9) == 5,
          "con luz debil manda el alcance luminoso");
    check(encendido_en(faro, 0.2) && !encendido_en(faro, 0.7) &&
          encendido_en(faro, 1.2) && !encendido_en(faro, 5),
          "patron Fl(2): dos destellos y luego oscuridad");
    check(encendido_en(faro, 10.2) == encendido_en(faro, 0.2),
          "el patron se repite cada periodo");
    std::cout << (fallos ? "HAY FALLOS\n" : "Todas las pruebas pasan\n");
    return fallos ? 1 : 0;
}

int main(int argc, char** argv) {
    if (argc > 1 && std::strcmp(argv[1], "--test") == 0) return pruebas();
    Faro faro{"Faro del Morro (ejemplo)", 36, 20, 2, 10, 0.5};
    std::cout << faro.nombre << "  " << caracter(faro)
              << "  altura " << faro.altura_m << " m\n";
    for (double obs : {2.0, 9.0, 20.0}) {
        std::cout << "Observador a " << obs << " m: alcance efectivo "
                  << alcance_efectivo_millas(faro, obs) << " millas\n";
    }
    std::cout << "Segundos 0..9 encendido: ";
    for (int t = 0; t < 10; t++) std::cout << (encendido_en(faro, t + 0.2) ? "#" : ".");
    std::cout << "\n";
    return 0;
}
