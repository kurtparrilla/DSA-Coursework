#include <stdio.h>

#define V 5
#define INF 999999

/* TASK 1: All-pairs shortest paths */
void floydWarshall(int dist[V][V]) {
  for (int k = 0; k < V; k++) {
    for (int i = 0; i < V; i++) {
      for (int j = 0; j < V; j++) {
        if (dist[i][k] != INF && dist[k][j] != INF) {
          int newDistance = dist[i][k] + dist[k][j];
          if (newDistance < dist[i][j]) {
            dist[i][j] = newDistance;
          }
        }
      }
    }
  }
}

int getShortestDistance(int dist[V][V], int src, int dest) {
  return dist[src][dest];
}

/* TASK 3: Count reachable cities within maximum cost */
int countReachableCities(int dist[V][V], int src, int maxCost) {
  int count = 0;
  for (int i = 0; i < V; i++) {
    if (i != src && dist[src][i] != INF && dist[src][i] < maxCost) {
      count++;
    }
  }
  return count;
}

/* TASK 4: Detect negative cycle */
int hasNegativeCycle(int dist[V][V]) {
  for (int i = 0; i < V; i++) {
    if (dist[i][i] < 0)
      return 1;
  }
  return 0;
}

/* PROVIDED: Print distance matrix */
void printMatrix(int dist[V][V]) {
  printf("       A    B    C    D    E\n");

  for (int i = 0; i < V; i++) {
    printf("%c  ", 'A' + i);

    for (int j = 0; j < V; j++) {
      if (dist[i][j] == INF) {
        printf("%5s", "INF");
      } else {
        printf("%5d", dist[i][j]);
      }
    }

    printf("\n");
  }
}

int main(void) {

  int dist[V][V] = {{0, 4, 11, INF, INF},
                    {INF, 0, 2, 5, INF},
                    {INF, INF, 0, 1, INF},
                    {7, INF, INF, 0, 3},
                    {INF, 6, INF, INF, 0}};

  printf("Initial Distance Matrix:\n");
  printMatrix(dist);

  /* TEST 1: Floyd-Warshall */
  floydWarshall(dist);

  printf("\nFinal Distance Matrix:\n");
  printMatrix(dist);

  /* TEST 2: Shortest distances */
  printf("\nShortest distance A to E: %d\n", getShortestDistance(dist, 0, 4));

  printf("Shortest distance E to A: %d\n", getShortestDistance(dist, 4, 0));

  printf("Shortest distance B to D: %d\n", getShortestDistance(dist, 1, 3));

  /* TEST 3: Reachable cities */
  printf("\nCities reachable from A within cost 7: %d\n",
         countReachableCities(dist, 0, 7));

  printf("Cities reachable from D within cost 8: %d\n",
         countReachableCities(dist, 3, 8));

  /* TEST 4: Negative cycle detection */
  printf("\nNegative cycle detected: %s\n",
         hasNegativeCycle(dist) ? "Yes" : "No");

  /* TEST 5: Graph containing a negative cycle */
  int negativeGraph[V][V] = {{0, 2, INF, INF, INF},
                             {-3, 0, INF, INF, INF},
                             {INF, INF, 0, INF, INF},
                             {INF, INF, INF, 0, INF},
                             {INF, INF, INF, INF, 0}};

  floydWarshall(negativeGraph);

  printf("Negative cycle in second graph: %s\n",
         hasNegativeCycle(negativeGraph) ? "Yes" : "No");

  return 0;
}
