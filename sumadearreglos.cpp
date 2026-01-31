#include <iostream>
#include <random>
#include <chrono>
#include <limits>
#include <omp.h>

#define N 10000000
#define chunk 50000
#define mostrar 10

void imprimeArreglo(float* d);

int main()
{
    std::cout << "=============================================\n";
    std::cout << "  Suma Paralela de Arreglos con OpenMP\n";
    std::cout << "  (N, chunk, mostrar, imprimeArreglo)\n";
    std::cout << "=============================================\n\n";

    // Arreglos dinámicos para manejar grandes cantidades de datos
    float* a = new float[N];
    float* b = new float[N];
    float* c_seq = new float[N];
    float* c_par = new float[N];
    int i;

    std::cout << "Inicializando " << N << " elementos...\n";

    // Generacion de datos aleatorios
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(0.0f, 100.0f);

    for (i = 0; i < N; i++)
    {
        a[i] = dist(gen);
        b[i] = dist(gen);
    }

    int pedazos = chunk;

    // Suma SECUENCIAL (tiempo)
    auto t1 = std::chrono::high_resolution_clock::now();
    for (i = 0; i < N; i++)
        c_seq[i] = a[i] + b[i];
    auto t2 = std::chrono::high_resolution_clock::now();
    double seq_ms = std::chrono::duration<double, std::milli>(t2 - t1).count();

    // Suma PARALELA (guia: shared/private/schedule)
    auto t3 = std::chrono::high_resolution_clock::now();

#pragma omp parallel for \
        shared(a, b, c_par, pedazos) private(i) \
        schedule(static, pedazos)
    for (i = 0; i < N; i++)
        c_par[i] = a[i] + b[i];

    auto t4 = std::chrono::high_resolution_clock::now();
    double par_ms = std::chrono::duration<double, std::milli>(t4 - t3).count();

    // Imprimir para comprobar
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo a:\n";
    imprimeArreglo(a);

    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo b:\n";
    imprimeArreglo(b);

    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo c (a+b):\n";
    imprimeArreglo(c_par);

    // Validacion (extra)
    bool ok = true;
    for (i = 0; i < N; i++)
    {
        if (c_seq[i] != c_par[i]) { ok = false; break; }
    }
    std::cout << "Validacion (secuencial vs paralelo): " << (ok ? "OK" : "FALLO") << "\n\n";

    // Numero de hilos usados
    int threads = 1;
#pragma omp parallel
    {
#pragma omp single
        threads = omp_get_num_threads();
    }

    // Speedup y eficiencia (extra para tu reporte)
    double speedup = (par_ms > 0.0) ? (seq_ms / par_ms) : 0.0;
    double eficiencia = (threads > 0) ? (speedup / threads) * 100.0 : 0.0;

    std::cout << "=========== Resultados ===========\n";
    std::cout << "Elementos (N):          " << N << "\n";
    std::cout << "Chunk (pedazos):        " << chunk << "\n";
    std::cout << "Hilos usados (OpenMP):  " << threads << "\n";
    std::cout << "Tiempo secuencial:      " << seq_ms << " ms\n";
    std::cout << "Tiempo paralelo:        " << par_ms << " ms\n";
    std::cout << "Speedup:                " << speedup << "x\n";
    std::cout << "Eficiencia:             " << eficiencia << "%\n";
    std::cout << "=================================\n";

    std::cout << "\nPresione ENTER para salir...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();

    // Liberar memoria
    delete[] a;
    delete[] b;
    delete[] c_seq;
    delete[] c_par;

    return 0;
}

void imprimeArreglo(float* d)
{
    for (int x = 0; x < mostrar; x++)
        std::cout << d[x] << " - ";
    std::cout << "\n\n";
}
