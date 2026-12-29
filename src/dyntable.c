#include "dyntable.h"

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "util.h"

/********************************************************************
 * dyn_table_t (Dynamic Table)
 ********************************************************************/
/*
	On alloue la memoire pour la structure ET le tableau.
	On l'alloue avec une taille de 1 car plus tard on double la taille.
	Et que 0*2=0
*/
struct dyn_table_t * new_dyn_table() {
	struct dyn_table_t * table = malloc(sizeof(struct dyn_table_t));
	if (table == NULL)
		ShowMessage("dyntable:new_dyn_table : The memory is full", 1);
	table->T = malloc(sizeof(void *));
	if (table->T == NULL)
		ShowMessage("dyntable:new_dyn_table : The memory is full", 1);
	table->size = 1;
	table->used = 0;
	return table;
}

// On verifie que la table existe et que elle est au moins aussi grande que la position qu'on recherche
void * get_dyn_table_data(const struct dyn_table_t * table, unsigned int position) {
	assert(table);
	assert(position < table->used);
	return table->T[position];
}

// On verifie que la table existe
unsigned int get_dyn_table_size(const struct dyn_table_t * table) {
	assert(table);
	return table->size;
}

// On verifie que la table existe
unsigned int get_dyn_table_used(const struct dyn_table_t * table) {
	assert(table);
	return table->used;
}

int dyn_table_is_empty(const struct dyn_table_t * table) {
	return get_dyn_table_used(table) == 0;
}

int dyn_table_is_full(const struct dyn_table_t * table) {
	return get_dyn_table_used(table) == get_dyn_table_size(table);
}

int dyn_table_is_quasi_empty(const struct dyn_table_t * table) {
	return get_dyn_table_used(table) <= get_dyn_table_size(table) / 4;
}

void set_dyn_table_data(struct dyn_table_t * table, unsigned int position, void * newData) {
	assert(table);
	assert(position < table->used);
	table->T[position] = newData;
}

void set_dyn_table_size(struct dyn_table_t * table, unsigned int newSize) {
	assert(table);
	table->size = newSize;
}

void increase_dyn_table_used(struct dyn_table_t * table) {
	assert(table);
	assert(table->used < table->size);
	table->used++;
}

void decrease_dyn_table_used(struct dyn_table_t * table) {
	assert(table);
	assert(table->used > 0);
	table->used--;
}

// appelle la fonction viewInt via la spécification ecrite "viewData"
void view_dyn_table(const struct dyn_table_t * table, void (*viewData)(const void *)) {
	for (unsigned int i = 0; i < get_dyn_table_used(table); i++) {
		viewData(get_dyn_table_data(table, i));
		printf(" ");
	}
	printf("\n");
}

// appelle la fonction freeInt via la spécification ecrite "freeData"
void delete_dyn_table(struct dyn_table_t * table, void (*freeData)(void *)) {
	assert(table);
	if (freeData != NULL)
		for (unsigned int i = 0; i < get_dyn_table_used(table); i++)
			freeData(get_dyn_table_data(table, i));
	free(table->T);
	free(table);
}

/**
 * Dédoubler la taille du tableau dynamique \p table.
 *
 * @param table
 */
static void scale_up(struct dyn_table_t * table) {
	assert(table);
	set_dyn_table_size(table, get_dyn_table_size(table) * 2);
	table->T = realloc(table->T, get_dyn_table_size(table) * sizeof(void *));
	if (table->T == NULL)
		ShowMessage("dyntable:scale_up : The memory is full", 1);
}


/**
 * Diviser par 2 la taille du tableau dynamique \p table.
 *
 * @param table
 */
static void scale_down(struct dyn_table_t * table) {
	assert(table);
	set_dyn_table_size(table, get_dyn_table_size(table) / 2);
	table->T = realloc(table->T, get_dyn_table_size(table) * sizeof(void *));
	if (table->T == NULL)
		ShowMessage("dyntable:scale_down : Error while resizing the table", 1);
}


void dyn_table_insert(struct dyn_table_t * table, void *data) {
	if (dyn_table_is_full(table))
		scale_up(table);
	increase_dyn_table_used(table);
	set_dyn_table_data(table, get_dyn_table_used(table) - 1, data);
}

void * dyn_table_remove(struct dyn_table_t * table) {
	assert(!dyn_table_is_empty(table));
	void * data = get_dyn_table_data(table, get_dyn_table_used(table) - 1);
	decrease_dyn_table_used(table);
	// La taille ne descend jamais en dessous de 1 (2*0)
	if (get_dyn_table_size(table) > 1 && dyn_table_is_quasi_empty(table))
		scale_down(table);
	return data;
}

// variable temporaire
void dyn_table_swap_nodes_data(struct dyn_table_t * table, unsigned int pos1, unsigned int pos2) {
	void * data = get_dyn_table_data(table, pos1);
	set_dyn_table_data(table, pos1, get_dyn_table_data(table, pos2));
	set_dyn_table_data(table, pos2, data);
}