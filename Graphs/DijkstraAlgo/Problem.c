#include <limits.h>
#include <stdio.h>
#define V 6

void dikstra(int graph[][V], int source, int destination) {
  int dist[V];
  int pred[V];
  int visited[V];
  for (int i = 0; i < V; i++) {
    dist[i] = INT_MAX;
    pred[i] = -1;
    visited[i] = 0;
  }
  dist[source] = 0;

  for (int start = 0; start < V; start++) {
    // Find minimum
    int minIndex = -1;
    int min = INT_MAX;
    for (int i = 0; i < V; i++) {
      if (dist[i] < min && !visited[i]) {
        min = dist[i];
        minIndex = i;
      }
    }
    if (minIndex == -1)
      break;
    visited[minIndex] = 1;
    if (visited[destination] == 1)
      break;
    for (int v = 0; v < V; v++) {
      if (graph[minIndex][v] > 0 && !visited[v]) {
        int newDistance = dist[minIndex] + graph[minIndex][v];
        if (newDistance < dist[v]) {
          dist[v] = newDistance;
          pred[v] = minIndex;
        }
      }
    }
  }
  const char labels[] = "ABCDEF";
  printf("Source: %c\n", labels[source]);
  printf("Destination: %c\n", labels[destination]);

  if (!visited[destination]) {
    puts("Shortest Path: none");
    return;
  }

  int path[V];
  int count = 0;
  for (int vertix = destination; vertix != -1; vertix = pred[vertix]) {
    path[count] = vertix;
    count++;
  }

  printf("Shortest Path: ");
  for (int i = count - 1; i >= 0; i--) {
    printf("%c", labels[path[i]]);
    if (i > 0) {
      printf(" -> ");
    }
  }
  printf("\nTotal Cost: %d\n", dist[destination]);
}
int main() {
  int graph[V][V] = {{0, 9, 4, 0, 0, 0}, {9, 0, 2, 5, 0, 0},
                     {4, 2, 0, 7, 3, 0}, {0, 5, 7, 0, 1, 0},
                     {0, 0, 3, 1, 0, 0}, {0, 0, 0, 0, 0, 0}};
  int source, destination;
  scanf("%d %d", &source, &destination);
  dikstra(graph, source, destination);
  return 0;
}
