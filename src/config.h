// Número de intentos (idealmente no más de 2*10^9, ocupa mucha memoria, este caso 16gb en teoría)
// 2*10^9 -> 16gb    2*10^8 -> 1.6gb    2*10^7 -> 160mb
#define NUM_INTENTOS 200000000

// Parámetros para ejemplares generados al azar
// Probabilidad de que un usuario acceda (ataque) una ip
#define ATK_PROB 50
// Número de usuarios (DEBE SER MENOR O IGUAL A 64) también tener encuenta que la complejidad es O(2^n)
// sin tomar en cuenta todo el tiempo extra y memoria que usamos para generar el caso al azar sin repetir, pero puede que
// encontremos la respuesta antes, solo es el peor caso
#define NUM_USUARIOS 64
// Número de minutos 
#define NUM_MINUTOS 60
// Tamaño máximo de la coalición, mientras más pequeño más dificil es encontrarla, mínimo 2 ya que sino no sería una coalición
#define K 5

// Definir una semilla en el config
// #define SEMILLA 1

// Modos, únicamente tener uno activo a la vez, comentar los demás

// No conversión desde vertex cover y ejemplar de prueba fijo (fija también los parametros del ejemplar [NUM_USUARIOS, NUM_MINUTOS, K])
// #define NOCONV
// No conversión desde vertex cover y ejemplar generado aleatoriamente
// #define RANDNOCONV

// Conversion desde vertex cover con ejemplar fijo (también fija [n_usrs, n_mins, k, n_vert, n_arist, k_vc])
#define EXGRAPH

// Conversion desde vertex cover con ejemplar generado aleatoriamente requiere los parámetros de abajo (N_VERT, N_ARIST, K_VC)
// es mucho más lenta que el ejemplar aleatorio ya que las aristas se pueden repetir
// #define RANDGRAPH

// Número de vertices = número de usuarios, entonces debe ser <= 30, tiempo O(2^n)
// #define N_VERT 20
// Número de aristas = número de minutos
// #define N_ARIST 150
// k de la cubierta de vértices, mientras más pequeño más difícil
// #define K_VC 15