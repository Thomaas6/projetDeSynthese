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
	if (node == NULL)
		ShowMessage("list:new_list_node : The memory is full", 1);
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



void set_list_size(struct list_t * L, unsigned int newSize){
	assert(L);
	L->size=newSize;
}

void set_list_head(struct list_t * L, struct list_node_t * newHead){
	assert(L);
	L->head=newHead;
}

void set_list_tail(struct list_t * L, struct list_node_t * newTail) {
	assert(L);
	L->tail=newTail;
}

void delete_list(struct list_t * L, void (*freeData)(void *)) {
	assert(L);
	struct list_node_t * node = get_list_head(L);
	while (node != NULL) {
		struct list_node_t * suivant = get_successor(node);
		if (freeData != NULL)
			freeData(get_list_node_data(node));
		free(node);
		node = suivant;
	}
	free(L);
}

void view_list(const struct list_t * L, void (*viewData)(const void *)) {
	assert(L);
	assert(viewData);
	struct list_node_t * node = get_list_head(L);
	while (node != NULL) {
		viewData(get_list_node_data(node));
		node = get_successor(node);
	}
}

void list_insert_first(struct list_t * L, void * data) {
	assert(L);
	struct list_node_t * node = new_list_node(data);
	set_successor(node, get_list_head(L));
	if (get_list_head(L) != NULL)
		set_predecessor(get_list_head(L), node);
	else // la liste etait vide : node est aussi le dernier
		set_list_tail(L, node);
	set_list_head(L, node);
	increase_list_size(L);
}

void list_insert_last(struct list_t * L, void * data) {
	assert(L);
	struct list_node_t * node = new_list_node(data);
	set_predecessor(node, get_list_tail(L));
	if (get_list_tail(L) != NULL)
		set_successor(get_list_tail(L), node);
	else // la liste etait vide : node est aussi le premier
		set_list_head(L, node);
	set_list_tail(L, node);
	increase_list_size(L);
}

void list_insert_after(struct list_t * L, void * data, struct list_node_t * node) {
	assert(L);
	assert(node);
	if (node == get_list_tail(L)) {
		list_insert_last(L, data);
		return;
	}
	struct list_node_t * newNode = new_list_node(data);
	set_predecessor(newNode, node);
	set_successor(newNode, get_successor(node));
	// le voisin de droite de node a maintenant newNode a sa gauche
	set_predecessor(get_successor(node), newNode);
	set_successor(node, newNode);
	increase_list_size(L);
}

void * list_remove_first(struct list_t * L) {
	assert(L);
	assert(!list_is_empty(L));
	struct list_node_t * retire = get_list_head(L);
	void * data = get_list_node_data(retire);
	set_list_head(L, get_successor(retire));
	if (get_list_head(L) != NULL)
		set_predecessor(get_list_head(L), NULL);
	else // la liste est devenue vide
		set_list_tail(L, NULL);
	free(retire);
	decrease_list_size(L);
	return data;
}

void * list_remove_last(struct list_t * L) {
	assert(L);
	assert(!list_is_empty(L));
	struct list_node_t * retire = get_list_tail(L);
	void * data = get_list_node_data(retire);
	set_list_tail(L, get_predecessor(retire));
	if (get_list_tail(L) != NULL)
		set_successor(get_list_tail(L), NULL);
	else // la liste est devenue vide
		set_list_head(L, NULL);
	free(retire);
	decrease_list_size(L);
	return data;
}

void * list_remove_node(struct list_t * L, struct list_node_t * node) {
	assert(L);
	assert(node);
	if (node == get_list_head(L))
		return list_remove_first(L);
	if (node == get_list_tail(L))
		return list_remove_last(L);

	void * data = get_list_node_data(node);
	// les deux voisins de node se relient entre eux
	set_successor(get_predecessor(node), get_successor(node));
	set_predecessor(get_successor(node), get_predecessor(node));
	free(node);
	decrease_list_size(L);
	return data;
}

void list_swap_nodes_data(struct list_node_t * node1, struct list_node_t * node2) {
	assert(node1);
	assert(node2);
	void * temp = get_list_node_data(node1);
	set_list_node_data(node1, get_list_node_data(node2));
	set_list_node_data(node2, temp);
}

int list_data_exist(struct list_t * L, void * data) {
	assert(L);
	struct list_node_t * node = get_list_head(L);
	while (node != NULL) {
		if (get_list_node_data(node) == data)
			return 1;
		node = get_successor(node);
	}
	return 0;
}