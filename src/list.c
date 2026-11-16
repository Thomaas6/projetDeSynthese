#include "list.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "util.h"

/********************************************************************
 * list_node_t
 ********************************************************************/

/**
 * Construit et initialise un nouveau nœud d'une liste doublement chaînée.
 * Le paramètre \p data correspond à la donnée à affecter au nouveau nœud.
 * 
 * @param[in] data
 * @return le nouveau nœud créé
 */
static struct list_node_t * new_list_node(void * data) {
	struct list_node_t * node = malloc(sizeof(struct list_node_t)); // Alloue et crée un noeud  

	node->data = data; // Initialise le noeud

	node->predecessor = NULL; 
	node->successor = NULL;

	return node;
}

void * get_list_node_data(const struct list_node_t * node) {
	assert(node); // Verifie si node existe
	return node->data;
}

struct list_node_t * get_successor(const struct list_node_t* node) {
	assert(node); // Verifie si node existe
	return node->successor;
}

struct list_node_t * get_predecessor(const struct list_node_t * node) {
	assert(node); // Verifie si node existe
	return node->predecessor;
}

void set_list_node_data(struct list_node_t * node, void * newData) {
	assert(node); // Verifie si node existe
	node->data = newData;
}

void set_successor(struct list_node_t * node, struct list_node_t * newSuccessor) {
	assert(node); // Verifie si node existe
	node->successor = newSuccessor;
}

void set_predecessor(struct list_node_t * node, struct list_node_t * newPredecessor) {
	assert(node); // Verifie si node existe
	node->predecessor = newPredecessor;
}

/********************************************************************
 * list_t (Double-Linked List)
 ********************************************************************/

struct list_t * new_list() {
	struct list_t * L = malloc(sizeof(struct list_t));
	assert(L);
	L->head = NULL;
	L->size = 0;
	L->tail = NULL;
	return(L);
	//A CHECK
}

int list_is_empty(const struct list_t * L) {
	assert(L);
	if (L->head == 0){
		return 1;
	
	}
	return 0;
	//A CHECK

}

unsigned int get_list_size(const struct list_t * L) {
	assert(L);
	return(L->size);
	//A CHECK
}

struct list_node_t * get_list_head(const struct list_t * L) {
	assert(L);
	return(L->head);
	//A CHECK
}

struct list_node_t * get_list_tail(const struct list_t * L) {
	assert(L);
	return(L->tail);
	//A CHECK
}

void increase_list_size(struct list_t * L) {
	assert(L);
	++L->size;
	//A CHECK
}

void decrease_list_size(struct list_t * L) {
	assert(L);
	assert(L->size>0);
	--L->size;
	//A CHECK
}

void set_list_size(struct list_t * L, unsigned int newSize) {
	// TO DO
}

void set_list_head(struct list_t * L, struct list_node_t * newHead) {
	// TO DO
}

void set_list_tail(struct list_t * L, struct list_node_t * newTail) {
	// TO DO
}

void delete_list(struct list_t * L, void (*freeData)(void *)) {
	// TO DO
}

void view_list(const struct list_t * L, void (*viewData)(const void *)) {
	// TO DO
}

void list_insert_first(struct list_t * L, void * data) {
	// TO DO
}

void list_insert_last(struct list_t * L, void * data) {
	// TO DO
}

void list_insert_after(struct list_t * L, void * data, struct list_node_t * node) {
	// TO DO
}

void * list_remove_first(struct list_t * L) {
	assert(L);
	assert(!list_is_empty(L));
	struct list_node_t * retire = L->head;
	void * data = retire->data;
	L->head = retire->successor;
	if (L->head != NULL) L->head->predecessor = NULL; 
	else L->tail = NULL; 
	free(retire);
	decrease_list_size(L);
	return(data);
	//A CHECK
}


void * list_remove_last(struct list_t * L) {
	assert(L);
	assert(!list_is_empty(L));
	struct list_node_t * retire = L->tail;
	void * data = retire->data;
	L->tail = retire->predecessor;
	if (L->tail != NULL) L->tail->successor = NULL; 
	else L->head = NULL; 
	free(retire);
	decrease_list_size(L);
	return(data);
	//A CHECK
}

void * list_remove_node(struct list_t * L, struct list_node_t * node) {
	//TO DO
}

void list_swap_nodes_data(struct list_node_t * node1, struct list_node_t * node2) {
	assert(node1);
	assert(node2);
	void * temp = node1->data;
	node1->data = node2->data;
	node2->data = temp;
	//A CHECK
}

int list_data_exist(struct list_t * L, void * data) {
	// TO DO
}