#include <stdio.h>

#define MAX_V 100

typedef struct {
  int neighbors[MAX_V];
  int count;
  int visited;
} Vertex;

typedef struct {
  Vertex *vertices;
  int size;
} Graph;

void init_graph(Graph *graph, Vertex *vertices, int size)
{
  graph->vertices = vertices;
  graph->size = size;

  for (int i = 0; i < size; i++) {
    vertices[i].count = 0;
    vertices[i].visited = 0;
  }
}

void add_edge(Graph *graph, int u, int v)
{
  Vertex *vertex = &graph->vertices[u];

  if (vertex->count >= MAX_V) return;

  vertex->neighbors[vertex->count++] = v;
}

void dfs(Graph *graph, int id)
{
  Vertex *v = &graph->vertices[id];
  v->visited = 1;

  printf("%d ", id);

  for (int i = 0; i < v->count; i++) {
    int next = v->neighbors[i];

    if (graph->vertices[next].visited) continue;

    dfs(graph, next);
  }
}

int main(void)
{
  int size, edges, start, u, v;

  if (scanf("%d%d", &size, &edges) != 2 || size <= 0 || size > MAX_V || edges < 0) return 0;

  Vertex vertices[size];
  Graph graph;

  init_graph(&graph, vertices, size);

  for (int i = 0; i < edges; i++) {
    if (scanf("%d%d", &u, &v) != 2 || u < 0 || u >= size || v < 0 || v >= size) return 0;
    add_edge(&graph, u, v);
  }

  if (scanf("%d", &start) != 1 || start < 0 || start >= size) return 0;

  dfs(&graph, start);

  putchar('\n');
  return 0;
}