#include <iostream>
#include <omp.h>

#define N 1000000000L * 2
#define mostrar 10

void imprimeArreglo(float *d);

int main() {
   std::cout << "=== Diagnóstico de Rendimiento OpenMP ===" << std::endl;
   std::cout << "Tamaño del arreglo: " << N << " (" << (N * sizeof(float) / (1024.0 * 1024 * 1024)) << " GB por arreglo)" << std::endl;
   std::cout << "Threads disponibles: " << omp_get_max_threads() << std::endl;
   std::cout << std::endl;

   float *a = new float[N];
   float *b = new float[N];
   float *c = new float[N];

    // Inicialización de arreglos en paralelo.
   #pragma omp parallel for
   for (long i = 0; i < N; i++) {
      a[i] = i * 10.0f;
      b[i] = (i + 3) * 3.7f;
   }

   std::cout << "--- Comparación por número de threads ---" << std::endl;
    
   // Obtenemos número máximo de threads disponibles
   int max_threads = omp_get_max_threads();
    
   // Ejecutamos la suma con diferente cantidad de threads
   for (int num_threads = 1; num_threads <= max_threads; num_threads *= 2) {
      omp_set_num_threads(num_threads);
      
      double inicio = omp_get_wtime();
      
      // Ejecución de la suma en paralelo
      #pragma omp parallel for schedule(static)
      for (long i = 0; i < N; i++){
         c[i] = a[i] + b[i];
      }

      // Cálculo del tiempo y ancho de banda
      double tiempo = omp_get_wtime() - inicio;
      double bandwidth = (3.0 * N * sizeof(float)) / (tiempo * 1e9); // GB/s
        
      std::cout << "Threads: " << num_threads 
         << "\tTiempo: " << tiempo * 1000 << " ms"
         << "\tAncho de banda: " << bandwidth << " GB/s" << std::endl;
    }

   std::cout << std::endl << "--- Primeros " << mostrar << " valores ---" << std::endl;
   std::cout << "Arreglo c: ";
    
   imprimeArreglo(c);

   delete[] a;
   delete[] b;
   delete[] c;

   return 0;
}

void imprimeArreglo(float *d) {
   for (int x = 0; x < mostrar; x++) {
      std::cout << d[x] << " ";
   }
   
   std::cout << std::endl;
}