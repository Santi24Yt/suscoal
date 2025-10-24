#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "uriencode.h"
#include "config.h"

// Parámetros de los problemas, no modificar aquí, se pueden cambiar en config.h
// Número de usuarios
int n_usrs = NUM_USUARIOS;
// Número de minutos, recordemos que en número de ips es igual al de minutos
int n_mins = NUM_MINUTOS;
// Coalición de tamaño a lo más k
int k = K;
// Número de intentos de adivinación aleatoria, si no es igual al máximo puede que no encuentre una solución
// max = 2^n
unsigned long long n_intent = NUM_INTENTOS;
// Arreglo de casos que ya se han usados para no repetir, tamaño = número de intentos (max = 2^n)
// se recorre cada que hacemos un intento, no es eficiente ni en memoria ni tiempo si el número de intentos es muy grande
unsigned long long* usados;
// Tamaño actual del arreglo de casos usados
unsigned long long n_usados = 0;
// Arreglo para guardar solución
int* sol;
// Tamaño del arreglo
int n_sol = 0;

// Arreglo de las ip que serán atacadas
int* ips_atc;
// Función I(u, m), el registro, contiene que ip fue atacada por que usuario en que minuto
int** I;

/**
 * @brief Inicialización de memoria para los arreglos dinámicos
 */
void init()
{
  #ifdef NOCONV
  n_usrs = 5;
  n_mins = 4;
  k = 2;
  #endif

  // "El ataque se llevó a cabo accediendo a t direcciones IP distintas durante t minutos consecutivos"
  ips_atc = (int*)calloc(n_mins, sizeof(int));
  I = (int**)calloc(n_usrs, sizeof(int*));
  for (int i = 0; i < n_usrs; i++)
  {
    I[i] = (int*)calloc(n_mins, sizeof(int));
  }
  // Si el número de intentos es mayor al número total de casos entonces realizar solo los intentos
  // necesarios para cubrir todos los casos
  if (n_intent > (unsigned long long)(1ull << (unsigned long long)(n_usrs-1)))
  {
    n_intent = (1 << (unsigned long long)(n_usrs-1));
  }
  usados = (unsigned long long*)calloc(n_intent, sizeof(unsigned long long));

  // Si estamos en modo que no convierte desde vertex cover y no aleatorio inicializarlos con
  // un caso particular de ejemplo de coalición sospechosa
  #ifdef NOCONV
  ips_atc[0] = 11;
  ips_atc[1] = 22;
  ips_atc[2] = 33;
  ips_atc[3] = 44;

  I[0][0] = 11;
  I[1][1] = 22;
  I[1][2] = 33;
  I[2][3] = 44;
  I[3][0] = 11;
  I[3][1] = 22;
  I[3][3] = 44;
  I[4][2] = 33;
  I[4][3] = 44;
  #endif
}

/**
 * @brief Iniciar desde vertex cover, inicialización y llenado
 * @param n_vert número de vértices de la gráfica
 * @param n_arist número de aristas de la gráfica
 * @param arist arreglo de aristas de tamaño `n_arist`, las aristas son pares
 *              de vértices que están conectados
 * @param k_cover el k de la cubierta
 */
void desdevertex(int n_vert, int n_arist, int arist[][2], int k_cover)
{
  // En la reducción tenemos que
  // número de usuarios = número de vértices
  n_usrs = n_vert;
  // número de minutos = número de aristas
  n_mins = n_arist;
  // k = k
  k = k_cover;

  // Inicializamos la memoria
  init();

  // Generamos las ip de manera secuencial para que sean únicas y también ip > 0
  for (int i = 0; i < n_arist; i++)
  {
    ips_atc[i] = i+1;
  }

  // Las aristas unen dos usuarios que accedieron a una ip en el mismo minuto
  for (int i = 0; i < n_arist; i++)
  {
    int a = arist[i][0];
    int b = arist[i][1];
    I[a][i] = ips_atc[i];
    I[b][i] = ips_atc[i];
  }
}

/**
 * @brief Llenar de manera aleatoria el registro de accesos, la probabilidad de que un usuario
 *        acceda a una ip está dada por `ATK_PROB`
 */
void fillrand()
{
  for (int i = 0; i < n_mins; i++)
  {
    ips_atc[i] = i+1;
    for (int j = 0; j < n_usrs; j++)
    {
      if (rand() % 100 <= ATK_PROB)
      {
        I[j][i] = ips_atc[i];
      } else {
        I[j][i] = 0;
      }
    }
  }
}

// Si usamos el modo de gráfica aleatoria generar un arreglo de aristas que
// unan de manera aleatoria a los vértices
#ifdef RANDGRAPH
/**
 * @brief Generar arreglo de aristas aleatorias
 * @return Un arreglo dinámico de aristas
 */
int(* randarist())[2]
{
  int (*arist)[2] = calloc(N_ARIST, sizeof(int[2]));

  for (int i = 0; i < N_ARIST; i++)
  {
    arist[i][0] = rand() % N_VERT;
    do {
      arist[i][1] = rand() % N_VERT;
    } while(arist[i][0] == arist[i][1]);
  }

  return arist;
}
#endif


/**
 * @brief El verificador de la solución, se ejecuta en tiempo polinomial ya que es O(j*k) donde
 *        j = el número de minutos, k = número de usuarios en la coalición
 *        consiste en verificar que al menos un usuario de la coalición accedio a la ip en ese minuto.
 *        Verifica si para cada minuto alguno de los usuarios de la coalición accedió a la ip que fue
 *        atacada en ese minuto, se debe cumplir para todos los minutos.
 * @param coal Arreglo de la posible coalición
 * @param n_coal El número de elementos del arreglo
 * @return Devuelve 1 si es una coalición válida (sospechosa) y 0 en otro caso
 */
int verificador(int coal[], int n_coal)
{
  for (int min = 0; min < n_mins; min++)
  {
    int accedio = 0;
    for (int i_coal = 0; i_coal < n_coal; i_coal++)
    {
      int usr = coal[i_coal];
      if (I[usr][min] == ips_atc[min])
      {
        accedio = 1;
        break;
      }
    }
    if (accedio == 0)
    {
      return accedio;
    }
  }
  return 1;
}


/**
 * @brief Algoritmo de adivinación, hace un número fijo de intentos de encontrar la solución eligiendo un caso aleatorio
 *        de todos los casos posibles, lo guarda para no repetir ese caso nuevamente. No es eficiente para un número grande
 *        de intentos pero usualmente son muchos menos intentos que casos totales posibles ya que hay 2^n casos posibles
 * @return 1 si se encontró una coalición válida en el número de intentos especificados y 0 en otro caso
 */
int adivinanint()
{
  for (unsigned long long intento = 0; intento < (unsigned long long)n_intent; intento++)
  {
    // Arreglo para guardar la posible coalición, tamaño máximo = número de usuarios
    int coal[n_usrs];
    int n_coal = 0;
    // Bits que representan nuestro caso aleatorio ej.
    //  0  1  1  0  1  0
    // u5 u4 u3 u2 u1 u0
    // si un = 1 entonces en este caso si lo consideramos parte de la coalición
    unsigned long long mask = (unsigned long long)rand() % (1ull << (unsigned long long)(n_usrs-1));
    // Bandera para indicar si es necesario repetir la generación aleatoria del caso para que no se repita
    int rep = 0;

    // Revisar si ya fue usado ese caso y generar uno nuevo, repetir hasta encontrar uno que no haya sido usado
    // mientras más cerca estemos de haber usado todos los casos más se va a tardar.
    // Técnicamente podría nunca acabar si tenemos la mala suerte de nunca generar los últimos casos (es basado en probabilidad)
    // no es eficiente ya que no usamos una estructura de datos que nos de mejor tiempo de búsqueda
    do {
      rep = 0;
      for (unsigned long long i_usd = 0; i_usd < n_usados; i_usd++)
      {
        if (usados[i_usd] == mask)
        {
          rep = 1;
          mask = (unsigned long long)rand() % (1ull << (unsigned long long)(n_usrs-1));
          break;
        }
      }
    } while (rep);

    // Añadir el nuevo caso a los casos usados
    usados[n_usados] = mask;
    n_usados++;

    // Añadir a los usuarios a la posible coalición basado en los bits
    for (int usr = 0; usr < n_usrs; usr++)
    {
      if (mask & (unsigned long long)(1ull << (unsigned long long)usr))
      {
        coal[n_coal] = usr;
        n_coal++;
      }
    }

    // Si la coalición existe (mayor a 0), y es menor o igual a k (restricción del problema)
    // ejecutar el verificador con la posible coalición, y si se verifica entonces encontramos
    // una coalición sospechosa
    if (n_coal > 0 && n_coal <= k && verificador(coal, n_coal))
    {
      // Copiar la posible coalición a el arreglo del resultado
      sol = (int*)calloc(n_coal, sizeof(int));
      n_sol = n_coal;
      for (int i = 0; i < n_coal; i++)
      {
        sol[i] = coal[i];
      }

      // Imprimir la solución y en que número de intento se encontró
      printf("(%llu) coal { ", intento);
      for (int i_coal = 0; i_coal < n_coal; i_coal++)
      {
        printf("u%d ", coal[i_coal] + 1);
      }
      printf("}\n");
      return 1;
    }

    if (intento % 100000ull == 0)
    {
      printf("(%llu) procesando...\n", intento);
    }
  }
  // Si no se encuentra ninguna en el número de intentos indicarlo con 0
  return 0;
}

/**
 * @brief Imprimir el estado inicial del problema
 */
void printinit()
{
  printf("num. de usuarios (%d): ", n_usrs);
  for (int i = 0; i < n_usrs; i++)
  {
    printf("u%d ", i);
  }
  putchar('\n');
  printf("num. mins. (%d) = num. ips (%d)\n", n_mins, n_mins);
  printf("ips atacadas (%d): ", n_mins);
  printf("buscando coalicion sospechosa de tamaño %d\n", k);
  for (int i = 0; i < n_mins; i++)
  {
    printf("%d   ", ips_atc[i]);
  }
  putchar('\n');
  // Si hay a lo más 10 minutos imprimir el estado inicial (en otro caso solo imprimirá la solución)
  if (n_mins <= 10)
  {
    puts("----- registros");
    puts("usuario : ips accedidas");
    for (int i = 0; i < n_usrs; i++)
    {
      printf("u%d : \t", i);
      for (int j = 0; j < n_mins; j++)
      {
        int ip = I[i][j];
        if (ip == 0)
        {
          printf("--\t");
        } else {
          printf("%d\t", ip);
        }
      }
      putchar('\n');
    }
    puts("----- end\n");
  }
}

/**
 * @brief Crear un archivo .dot con la gráfica y el resultado (archivo de graphviz)
 */
void createdotfile()
{
  FILE *f = fopen("res.dot", "w");
  if (!f)
  {
    perror("error al crear archivo");
    return;
  }

  fprintf(f, "graph G {\n");

  // Añadir los usuarios a la gráfica
  for (int u = 0; u < n_usrs; u++)
  {
    int coal = 0;
    for (int i = 0; i < n_sol; i++)
    {
      if (sol[i] == u)
      {
        coal = 1;
        break;
      }
    }
    // Indicar si están en la coalición
    if (coal)
    {
      fprintf(f, "  u%d [style=filled, fillcolor=red, shape=circle];\n", u);
    } else {
      fprintf(f, "  u%d [shape=circle];\n", u);
    }
  }

  // Añadir las aristas
  for (int m = 0; m < n_mins; m++)
  {
    int acceden[n_usrs];
    int n_acc = 0;

    for (int u = 0; u < n_usrs; u++)
    {
      if (I[u][m] == ips_atc[m])
      {
        acceden[n_acc] = u;
        n_acc++;
      }
    }

    for (int i = 0; i < n_acc; i++)
    {
      for (int j = i + 1; j < n_acc; j++)
      {
        fprintf(f, "  u%d -- u%d [label=\"m%d\", fontsize=10];\n", acceden[i], acceden[j], m);
      }
    }
  }

  fprintf(f, "}\n");

  fclose(f);
  printf("archivo creado: res.dot\n");
}

// Función main
int main()
{
  time_t semilla;
  // En caso de que se indique una semilla usar una semilla, si no usar una aleatoria
  #ifdef SEMILLA
  semilla = SEMILLA;
  srand(SEMILLA);
  #else
  semilla = time(NULL);
  srand(semilla);
  #endif

  // Modos de ejecución
  #ifdef RANDNOCONV // No conversión desde vertex cover con caso aleatorio
  init();
  fillrand();
  #elif defined(NOCONV) // No conversión desde vertex cover con caso de ejemplo fijo
  init();
  #elif defined(RANDGRAPH) // Conversión desde vertex cover con gráfica aleatoria (puede que no tenga solución del tamaño a lo más k especificado-)
  #define GRAPH
  int (*arist)[2] = randarist();
  desdevertex(N_VERT, N_ARIST, arist, K_VC);
  #else // Conversión desde vertex cover con gráfica de ejemplo fija, n_urs = 15, n_mins = 20, k = 5
  #define GRAPH
  int arist[20][2] = {
        {0,5}, {0,6}, {1,6}, {1,7}, {2,7}, {2,8}, {3,8}, {3,9}, {4,9}, {4,10},
        {0,10}, {1,11}, {2,12}, {3,13}, {4,14}, {0,11}, {1,12}, {2,13}, {3,14}, {4,5}
  };
  desdevertex(15, 20, arist, 5);
  #endif

  printinit();

  // Adivinar solución y verificarla
  puts("<(num. intento) msg>");
  if (!adivinanint())
  {
    // Si ya se hicieron todos los intentos imprimir la solución o si no se encontró entonces no existe para ese k
    if (n_intent >= (1 << n_usrs))
    {
      printf("(%llu) no existe %llu de %llu posibilidades probadas", n_intent, n_intent, (1ull << (unsigned long long)(n_usrs-1)));
    } else {
      printf("(%llu) 404: no encontrada en %llu intentos (max: %llu).\n", n_intent, n_intent, (1ull << (unsigned long long)(n_usrs-1)));
    }
  }

  // Si estamos en cualquiera de los modos que inicia con una gráfica crear archivo .dot y desplegar link para ver en línea la gráfica
  #ifdef GRAPH
  putchar('\n');
  createdotfile();
  puts("ver en linea: ");
  putchar('\n');
  printf("https://dreampuf.github.io/GraphvizOnline/?engine=dot#");
  // Leer el archivo .dot y codificarlo para ponerlo en la url
  FILE *file = fopen("res.dot", "r");
  if (file)
  {
    char line[1024];
    while (fgets(line, sizeof(line), file))
    {
      char *encoded = uri_encode(line);
      if (encoded)
      {
        printf("%s", encoded);
        free(encoded);
      }
    }
    fclose(file);
  }
  putchar('\n');
  putchar('\n');
  #endif

  printf("semilla: %ld\n", semilla);

  // Liberar la memoria dinámica
  free(ips_atc);
  for (int i = 0; i < n_usrs; i++)
  {
    free(I[i]);
  }
  free(I);
  free(usados);
  free(sol);
  #ifdef RANDGRAPH
  free(arist);
  #endif

  return 0;
}
