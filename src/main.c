#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "uriencode.h"

#define ATK_PROB 50

int n_usrs = 5;
int n_mins = 4;
int k = 2;
int n_intent = 100;
int* usados;
int n_usados = 0;
int* sol;
int n_sol = 0;

int* ips_atc;
int** I;

void init()
{
  // "El ataque se llevó a cabo accediendo a t direcciones IP distintas durante t minutos consecutivos"
  ips_atc = (int*)calloc(n_mins, sizeof(int));
  I = (int**)calloc(n_usrs, sizeof(int*));
  for (int i = 0; i < n_usrs; i++)
  {
    I[i] = (int*)calloc(n_mins, sizeof(int));
  }
  if (n_intent > (1 << n_usrs))
  {
    n_intent = (1 << n_usrs);
  }
  usados = (int*)calloc(n_intent, sizeof(int));

  // Ejemplar de prueba
  // ips_atc[0] = 11;
  // ips_atc[1] = 22;
  // ips_atc[2] = 33;
  // ips_atc[3] = 44;

  // I[0][0] = 11;
  // I[1][1] = 22;
  // I[1][2] = 33;
  // I[2][3] = 44;
  // I[3][0] = 11;
  // I[3][1] = 22;
  // I[3][3] = 44;
  // I[4][2] = 33;
  // I[4][3] = 44;
}

void desdevertex(int n_vert, int n_arist, int arist[][2], int k_cover)
{
  n_usrs = n_vert;
  n_mins = n_arist;
  k = k_cover;

  init();

  for (int i = 0; i < n_arist; i++)
  {
    ips_atc[i] = i+1;
  }

  for (int i = 0; i < n_arist; i++)
  {
    int a = arist[i][0];
    int b = arist[i][1];
    I[a][i] = ips_atc[i];
    I[b][i] = ips_atc[i];
  }
}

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

int adivinanint()
{
  for (int intento = 0; intento < n_intent; intento++)
  {
    int coal[n_usrs];
    int mask = rand() % (1 << n_usrs);
    int n_coal = 0;
    int rep = 0;

    do {
      rep = 0;
      for (int i_usd = 0; i_usd < n_usados; i_usd++)
      {
        if (usados[i_usd] == mask)
        {
          rep = 1;
          mask = rand() % (1 << n_usrs);
          break;
        }
      }
    } while (rep);

    usados[n_usados] = mask;
    n_usados++;

    for (int usr = 0; usr < n_usrs; usr++)
    {
      if (mask & (1 << usr))
      {
        coal[n_coal] = usr;
        n_coal++;
      }
    }

    if (n_coal > 0 && n_coal <= k && verificador(coal, n_coal))
    {
      sol = (int*)calloc(n_coal, sizeof(int));
      n_sol = n_coal;
      for (int i = 0; i < n_coal; i++)
      {
        sol[i] = coal[i];
      }

      printf("(%d) coal { ", intento + 1);
      for (int i_coal = 0; i_coal < n_coal; i_coal++)
      {
        printf("u%d ", coal[i_coal] + 1);
      }
      printf("}\n");
      return 1;
    }
  }
  return 0;
}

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
  for (int i = 0; i < n_mins; i++)
  {
    printf("%d   ", ips_atc[i]);
  }
  putchar('\n');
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

void createdotfile()
{
  FILE *f = fopen("res.dot", "w");
  if (!f)
  {
    perror("error al crear archivo");
    return;
  }

  fprintf(f, "graph G {\n");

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
    if (coal)
    {
      fprintf(f, "  u%d [style=filled, fillcolor=red, shape=circle];\n", u);
    } else {
      fprintf(f, "  u%d [shape=circle];\n", u);
    }
  }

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

int main()
{
  #ifdef SEMILLA
    srand(SEMILLA);
  #else
    srand(time(NULL));
  #endif

  #ifdef NOCONV
  init();
  fillrand();
  #else
  int arist[6][2] = {
    {0,1},
    {0,2},
    {1,2},
    {1,3},
    {2,4},
    {3,4}
  };
  desdevertex(5, 6, arist, 3);
  #endif

  if (n_mins <= 10)
  {
    printinit();
  }

  puts("<(num. intento) msg>");
  if (!adivinanint())
  {
    if (n_intent >= (1 << n_usrs))
    {
      printf("(%d) no existe %d de %d posibilidades probadas", n_intent, (1 << n_usrs));
    } else {
      printf("(%d) 404: no encontrada en %d intentos (max: %d).\n", n_intent, n_intent, (1 << n_usrs));
    }
  }

  putchar('\n');
  createdotfile();
  puts("ver en linea: ");
  putchar('\n');
  printf("https://dreampuf.github.io/GraphvizOnline/?engine=dot#");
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

  free(ips_atc);
  for (int i = 0; i < n_usrs; i++)
  {
    free(I[i]);
  }
  free(I);
  free(usados);
  free(sol);

  return 0;
}
