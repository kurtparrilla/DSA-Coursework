
#include <limits.h>
#include <stdio.h>

#define V 6

void dijkstra(int graph[V][V], int source) {
  // Initialize
  int dist[V];
  int pred[V];
  int visited[V];

  for (int i = 0; i < V; i++) {
    dist[i] = INT_MAX;
    pred[i] = -1;
    visited[i] = 0;
  }
  dist[source] = 0;
  // Do this in every row
  for (int start = 0; start < V; start++) {
    // Find the index of the minimum
    int indexOfMin = -1;
    int min = INT_MAX;
    for (int i = 0; i < V; i++) {
      if (dist[i] < min && !visited[i]) {
        min = dist[i];
        indexOfMin = i;
      }
    }
    // Check if we find a minimum if we don't then we exit early
    if (indexOfMin == -1)
      break;
    // Here we check the distance and update.
    visited[indexOfMin] = 1;
    for (int v = 0; v < V; v++) {
      if (graph[indexOfMin][v] > 0 && !visited[v]) {
        int newDist = dist[indexOfMin] + graph[indexOfMin][v];
        if (newDist < dist[v]) {
          dist[v] = newDist;
          pred[v] = indexOfMin;
        }
      }
    }
  }
  printf("Vertex\tDistance\tPredecessor\n");
  for (int i = 0; i < V; i++) {
    printf("%c\t", 'A' + i);
    if (dist[i] == INT_MAX)
      printf("INF\t\t");
    else
      printf("%d\t\t", dist[i]);
    if (pred[i] == -1)
      printf("-\n");
    else
      printf("%c\n", 'A' + pred[i]);
  }
}

int main(void) {

  int graph[V][V] = {{0, 9, 4, 0, 0, 0}, {9, 0, 2, 5, 0, 10},
                     {4, 2, 0, 7, 3, 0}, {0, 5, 7, 0, 1, 6},
                     {0, 0, 3, 1, 0, 4}, {0, 10, 0, 6, 4, 0}};

  dijkstra(graph, 0);

  return 0;
}
