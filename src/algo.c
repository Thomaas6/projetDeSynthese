#include "algo.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>
#include <stdlib.h>

#include "util.h"
#include "dyntable.h"
#include "list.h"
#include "heap.h"
#include "graph.h"

#define INFINITY ULONG_MAX

static void view_dijkstra_heap_node(const void * node) {
	assert(node);
	struct heap_node_t * heap_node = (struct heap_node_t *) node;
	printf("(%lu, %s)", get_heap_node_key(heap_node), get_vertex_id(get_heap_node_data(heap_node)));
}

void Dijkstra(graph G, const char * source_name, int heap_type) {
	struct heap_t * h = new_heap(heap_type);
	int depart_trouvee = 0;

	// Au début : le départ est à 0, les autres villes à l'infini, toutes dans le tas
	for (unsigned int i = 0; i < get_dyn_table_used(G); ++i) {
		struct vertex_t * V = get_dyn_table_data(G, i);
		set_vertex_predecessor(V, NULL);
		if (strcmp(get_vertex_id(V), source_name) == 0) {
			set_vertex_total_distance(V, 0);
			depart_trouvee = 1;
		} else {
			set_vertex_total_distance(V, INFINITY);
		}
		unsigned int ticket = h->heap_insert(h, get_vertex_total_distance(V), V);
		set_vertex_dict_position(V, ticket);
	}
	if (!depart_trouvee)
		ShowMessage("algo:Dijkstra : The source does not exist in the graph", 1);

	while (!h->heap_is_empty(h)) {
		// On sort du tas la ville la plus proche
		struct heap_node_t * node = h->heap_extract_min(h);
		struct vertex_t * U = get_heap_node_data(node);
		free(node);

		// Les villes restantes ne sont pas accessibles depuis le départ
		if (get_vertex_total_distance(U) == INFINITY)
			break;

		// On regarde toutes les routes de U
		struct list_node_t * curr = get_list_head(get_vertex_incidence_list(U));
		while (curr != NULL) {
			struct edge_t * E = get_list_node_data(curr);

			// V est la ville à l'autre bout de la route
			struct vertex_t * V = get_edge_endpoint_U(E);
			if (V == U)
				V = get_edge_endpoint_V(E);

			// Est-ce plus court en passant par U ?
			unsigned long distance = get_vertex_total_distance(U) + get_edge_distance(E);
			if (distance < get_vertex_total_distance(V)) {
				set_vertex_total_distance(V, distance);
				set_vertex_predecessor(V, U);
				h->heap_increase_priority(h, get_vertex_dict_position(V), distance);
			}
			curr = get_successor(curr);
		}
	}
	h->delete_heap(h, free);
}

void view_solution(graph G, const char * source_name) {
	printf("Depart : %s\n", source_name);

	printf("\nVilles (nom distance predecesseur) :\n");
	for (unsigned int i = 0; i < get_dyn_table_used(G); ++i) {
		struct vertex_t * V = get_dyn_table_data(G, i);
		struct vertex_t * pred = get_vertex_predecessor(V);
		if (pred != NULL)
			printf("%s %lu %s\n", get_vertex_id(V), get_vertex_total_distance(V), get_vertex_id(pred));
		else if (strcmp(get_vertex_id(V), source_name) != 0)
			printf("%s non accessible\n", get_vertex_id(V));
	}

	printf("\nRoutes (en gras : celles des plus courts chemins) :\n");
	for (unsigned int i = 0; i < get_dyn_table_used(G); ++i) {
		struct vertex_t * U = get_dyn_table_data(G, i);
		struct list_node_t * curr = get_list_head(get_vertex_incidence_list(U));
		while (curr != NULL) {
			struct edge_t * E = get_list_node_data(curr);
			struct vertex_t * V = get_edge_endpoint_V(E);
			// Chaque route est dans deux listes : on l'affiche une seule fois
			if (get_edge_endpoint_U(E) == U) {
				if (get_vertex_predecessor(U) == V || get_vertex_predecessor(V) == U)
					printf("\033[1m%s -- %s (%u)\033[0m\n", get_vertex_id(U), get_vertex_id(V), get_edge_distance(E));
				else
					printf("%s -- %s (%u)\n", get_vertex_id(U), get_vertex_id(V), get_edge_distance(E));
			}
			curr = get_successor(curr);
		}
	}
}

void save_solution(const char * out_filename, graph G, const char * source_name) {
	FILE * f = fopen(out_filename, "w");
	if (f == NULL)
		ShowMessage("algo:save_solution : Error while opening the output file", 1);

	fprintf(f, "%u\n", get_dyn_table_used(G));
	fprintf(f, "%s\n", source_name);
	for (unsigned int i = 0; i < get_dyn_table_used(G); ++i) {
		struct vertex_t * V = get_dyn_table_data(G, i);
		struct vertex_t * pred = get_vertex_predecessor(V);
		if (pred != NULL)
			fprintf(f, "%s %lu %s\n", get_vertex_id(V), get_vertex_total_distance(V), get_vertex_id(pred));
		else if (strcmp(get_vertex_id(V), source_name) != 0)
			fprintf(f, "%s INF NULL\n", get_vertex_id(V)); // non accessible
	}
	fclose(f);
}