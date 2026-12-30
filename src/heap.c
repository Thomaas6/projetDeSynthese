#include "heap.h"

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <math.h>

#include "dyntable.h"
#include "tree.h"
#include "list.h"
#include "util.h"

/**********************************************************************************
 * heap_node_t
 **********************************************************************************/

/**
 * Construire et initialiser un nouveau noeud d'un tas.
 *
 * @param[in] key
 * @param[in] data
 * @return le nouveau noeud créé
 */
static struct heap_node_t * new_heap_node(unsigned long key, void * data) {
	struct heap_node_t * p = malloc(sizeof(struct heap_node_t));
	assert(p);
	p->data = data;
	p->key = key;
	p->dict_position = 0;
	return p;
}

unsigned long get_heap_node_key(const struct heap_node_t * node) {
	assert(node->data != NULL);
	return node->key;
}

void * get_heap_node_data(const struct heap_node_t * node) {
	assert(node->data != NULL);
	return node->data;
}

unsigned int get_heap_node_dict_position(const struct heap_node_t * node) {
	assert(node->data != NULL);
	return node->dict_position;
}

void set_heap_node_key(struct heap_node_t * node, unsigned long newKey) {
	assert(node->data != NULL);
	node->key = newKey;
}

void set_heap_node_data(struct heap_node_t * node, void * newData) {
    assert(node);
    node->data = newData;
}

void set_heap_node_dict_position(struct heap_node_t * node, unsigned int newPosition){
    assert(node->data != NULL);
    node->dict_position = newPosition;
}

//void view_heap_node(const struct heap_node_t * node, void (*viewData)(const void *)) {}
//void delete_heap_node(struct heap_node_t * node, void (*freeData)(void *)) {}

/**********************************************************************************
 * heap_t
 **********************************************************************************/

// type =
//    0 (Dynamic Table Heap)
//    1 (Complete Binary Tree Heap)
//    2 (Ordered List Heap)
struct heap_t * new_heap(int type) {
	struct heap_t * H = calloc(1, sizeof(struct heap_t));
	if (H == NULL) {
		ShowMessage("heap:new_heap : The memory is full", 1);
		return NULL;
	}
	H->dict = new_dyn_table();
	switch (type) {
		case 0:
			H->heap = new_dyn_table();
			H->heap_insert = dyn_table_heap_insert;
			H->heap_extract_min = dyn_table_heap_extract_min;
			H->heap_increase_priority = dyn_table_heap_increase_priority;
			H->heap_is_empty = dyn_table_heap_is_empty;
			H->view_heap = view_dyn_table_heap;
			H->delete_heap = delete_dyn_table_heap;
			break;
		case 1:
			H->heap = new_tree();
			H->heap_insert = tree_heap_insert;
			H->heap_extract_min = tree_heap_extract_min;
			H->heap_increase_priority = tree_heap_increase_priority;
			H->heap_is_empty = tree_heap_is_empty;
			H->view_heap = view_tree_heap;
			H->delete_heap = delete_tree_heap;
			break;
		case 2:
			H->heap = new_list();
			H->heap_insert = list_heap_insert;
			H->heap_extract_min = list_heap_extract_min;
			H->heap_increase_priority = list_heap_increase_priority;
			H->heap_is_empty = list_heap_is_empty;
			H->view_heap = view_list_heap;
			H->delete_heap = delete_list_heap;
			break;
		default:
			ShowMessage("heap:new_heap : Unknown heap type", 1);
			return NULL;
	}
	return H;
}

void * get_heap(const struct heap_t * H) {
	assert(H);
	return H->heap;
}

struct dyn_table_t * get_heap_dictionary(const struct heap_t * H) {
	assert(H);
	return H->dict;
}


/**********************************************************************************
 * ORDERED LIST HEAP
 **********************************************************************************/

// N'oubliez pas à mettre à jour le dictionnaire, si besoin !
unsigned int list_heap_insert(struct heap_t * H, unsigned long key, void * data) {
	struct list_t * L = get_heap(H);
	struct heap_node_t * node = new_heap_node(key, data);
	unsigned int dict_position = get_dyn_table_used(H->dict);
	set_heap_node_dict_position(node, dict_position);

	// On part de la fin et on recule tant que les clés sont plus grandes
	struct list_node_t * curr = get_list_tail(L);
	while (curr != NULL && get_heap_node_key(get_list_node_data(curr)) > key)
		curr = get_predecessor(curr);

	if (curr == NULL) { // aucune clé plus petite : node devient le premier
		list_insert_first(L, node);
		dyn_table_insert(H->dict, get_list_head(L));
	} else {
		list_insert_after(L, node, curr);
		dyn_table_insert(H->dict, get_successor(curr));
	}
	return dict_position;
}

// N'oubliez pas à mettre à jour le dictionnaire, si besoin !
struct heap_node_t * list_heap_extract_min(struct heap_t * H) {
	struct heap_node_t * min = list_remove_first(get_heap(H));
	set_dyn_table_data(H->dict, get_heap_node_dict_position(min), NULL);
	return min;

}

// N'oubliez pas à mettre à jour le dictionnaire, si besoin !
void list_heap_increase_priority(struct heap_t * H, unsigned int dict_position, unsigned long newKey) {
		struct list_node_t * curr = get_dyn_table_data(H->dict, dict_position);
	set_heap_node_key(get_list_node_data(curr), newKey);

	// On avance vers la tête tant que l'élément d'avant a une clé plus grande
	struct list_node_t * prev = get_predecessor(curr);
	while (prev != NULL && get_heap_node_key(get_list_node_data(prev)) > newKey) {
		struct heap_node_t * prev_node = get_list_node_data(prev);
		list_swap_nodes_data(prev, curr);
		dyn_table_swap_nodes_data(H->dict, dict_position, get_heap_node_dict_position(prev_node));
		curr = prev;
		prev = get_predecessor(curr);
	}
}

int list_heap_is_empty(const void * H) {
	return list_is_empty(get_heap(H));
}

void view_list_heap(const struct heap_t * H, void (*viewHeapNode)(const void *)) {
	view_list(get_heap(H), viewHeapNode);
}

void delete_list_heap(struct heap_t * H, void (*freeHeapNode)(void *)) {
	delete_list(get_heap(H), freeHeapNode);
	delete_dyn_table(H->dict, NULL);
	free(H);
}



/**********************************************************************************
 * DYNAMIC TABLE HEAP
 **********************************************************************************/

/**
 * Corrige la position de l'élément à la position \p position du tas \p H
 * en le comparant avec son père ((position -1) / 2) et en l'échangeant avec lui si nécessaire.
 * Le dictionnaire est mis à jour en même temps.
 *
 * Procédure récursive.
 *
 * @param[in] H
 * @param[in] position
 */
static void dyn_table_heap_update_upwards(struct heap_t * H, unsigned int position) {
    if (position == 0) return;

    struct dyn_table_t * heap = H->heap;
    unsigned int parent = (position - 1) / 2;
    struct heap_node_t * node = get_dyn_table_data(heap, position);
    struct heap_node_t * parent_node = get_dyn_table_data(heap, parent);

    if (parent_node->key <= node->key){
        return;
    }

    dyn_table_swap_nodes_data(heap, position, parent);
    *(int *)get_dyn_table_data(H->dict, node->dict_position) = parent;
    *(int *)get_dyn_table_data(H->dict, parent_node->dict_position) = position;

    dyn_table_heap_update_upwards(H, parent);   
}

/**
 * Corrige la position de l'élément à la position \p position en le comparant avec ses fils
 * (2*position+1, 2*position+2) et en l'échangeant avec le fils de la plus grande priorité si nécessaire.
 * Le dictionnaire est mis à jour en même temps.
 *
 * Procédure récursive.
 *
 * @param[in] H
 * @param[in] position
 */
static void dyn_table_heap_update_downwards(struct heap_t * H, unsigned int position) {
    struct dyn_table_t * heap = H->heap;
    unsigned int size = get_dyn_table_used(heap);
    unsigned int child = 2 * position + 1;
    if (child >= size) return;

    struct heap_node_t * child_node = get_dyn_table_data(heap, child);
    if (child + 1 < size){
        struct heap_node_t * right = get_dyn_table_data(heap, child + 1);
        if (right->key < child_node->key){
            child++;
            child_node = right;
        }
    }
    struct heap_node_t * node = get_dyn_table_data(heap, position);
    if (node->key <= child_node->key){
        return;
    }
    dyn_table_swap_nodes_data(heap, position, child);
    *(int *)get_dyn_table_data(H->dict, node->dict_position) = child;
    *(int *)get_dyn_table_data(H->dict, child_node->dict_position) = position;

    dyn_table_heap_update_downwards(H, child);   
}

unsigned int dyn_table_heap_insert(struct heap_t * H, unsigned long key, void * data) {

    struct dyn_table_t * heap = (struct dyn_table_t *) H->heap;
    struct heap_node_t * node = malloc(sizeof(struct heap_node_t));
    unsigned int dict_position = get_dyn_table_used(H->dict);

    node->key = key;
    node->data = data;
    node->dict_position = dict_position;
    int * position = malloc(sizeof(int));

    *position = get_dyn_table_used(heap);

    dyn_table_insert(H->dict, position);
    dyn_table_insert(heap, node);

    unsigned int i = get_dyn_table_used(heap) - 1;

    while (i > 0) {
        unsigned int parent = (i - 1) / 2;
        struct heap_node_t * parent_node =(struct heap_node_t *) get_dyn_table_data(heap, parent);
        struct heap_node_t * current_node =(struct heap_node_t *) get_dyn_table_data(heap, i);
        if (parent_node->key <= current_node->key) {
            break;
        }
        dyn_table_swap_nodes_data(heap, parent, i);

        parent_node = (struct heap_node_t *)get_dyn_table_data(heap, parent);

        current_node = (struct heap_node_t *)get_dyn_table_data(heap, i);
        int * parent_position =(int *) get_dyn_table_data(H->dict, parent_node->dict_position);
        int * current_position =(int *) get_dyn_table_data(H->dict, current_node->dict_position);

        *parent_position = parent;
        *current_position = i;
        i = parent;
    }
    return dict_position;
}

struct heap_node_t * dyn_table_heap_extract_min(struct heap_t * H) {
    struct dyn_table_t * heap = H->heap;

    if (dyn_table_is_empty(heap)){
        return NULL;
    }
    struct heap_node_t * min = get_dyn_table_data(heap, 0);
    unsigned int last = get_dyn_table_used(heap) - 1;
    free(get_dyn_table_data(H->dict, min->dict_position));
    set_dyn_table_data(H->dict, min->dict_position, NULL);

    if (last == 0) {
        dyn_table_remove(heap);
        return min;
    }
    struct heap_node_t * node = get_dyn_table_data(heap, last);
    set_dyn_table_data(heap, 0, node);
    dyn_table_remove(heap);

    *(int *)get_dyn_table_data(H->dict, node->dict_position) = 0;
    unsigned int i = 0;
    unsigned int size = get_dyn_table_used(heap);

    while (2 * i + 1 < size) {
        unsigned int child = 2 * i + 1;
        if (child + 1 < size &&((struct heap_node_t *)get_dyn_table_data(heap, child + 1))->key < ((struct heap_node_t *)get_dyn_table_data(heap, child))->key){
            child++;
        }
        struct heap_node_t * child_node = get_dyn_table_data(heap, child);
        if (node->key <= child_node->key){
            break;
        }
        dyn_table_swap_nodes_data(heap, i, child);
        *(int *)get_dyn_table_data(H->dict, node->dict_position) = child;
        *(int *)get_dyn_table_data(H->dict, child_node->dict_position) = i;
        i = child;
    }
    return min;
}

void dyn_table_heap_increase_priority(struct heap_t * H, unsigned int dict_position, unsigned long newKey) {
    struct dyn_table_t * heap = H->heap;
    int pos = *(int *)get_dyn_table_data(H->dict, dict_position);
    struct heap_node_t * node = get_dyn_table_data(heap, pos);

    node->key = newKey;
    while (pos > 0) {
        unsigned int parent = (pos - 1) /2;
        struct heap_node_t * parent_node = get_dyn_table_data(heap, parent);

        if (parent_node->key <= node->key){
            break;
		}

        dyn_table_swap_nodes_data(heap, pos, parent);

        *(int *)get_dyn_table_data(H->dict, node->dict_position) = parent;
        *(int *)get_dyn_table_data(H->dict, parent_node->dict_position) = pos;
        pos =parent;
    }
}

int dyn_table_heap_is_empty(const void * H) {
    const struct heap_t * heap = H;
    return dyn_table_is_empty(heap->heap);
}

void view_dyn_table_heap(const struct heap_t * H, void (*viewHeapNode)(const void *)) {
    struct dyn_table_t * heap = H->heap;
    for (unsigned int i = 0; i < get_dyn_table_used(heap); i++) {
        viewHeapNode(get_dyn_table_data(heap, i));
    }
}

void delete_dyn_table_heap(struct heap_t * H, void (*freeHeapNode)(void *)) {
    struct dyn_table_t * heap = H->heap;
    for (unsigned int i = 0; i < get_dyn_table_used(heap); i++) {
        struct heap_node_t * node = get_dyn_table_data(heap, i);
        if (freeHeapNode != NULL)
            freeHeapNode(node);
    }
    delete_dyn_table(heap, NULL);
    delete_dyn_table(H->dict, free);
    free(H);
}
/**********************************************************************************
 * COMPLETE BINARY TREE HEAP
 **********************************************************************************/

/**
 * Corrige la position du nœud à la position \p position
 * de l'arbre raciné à \p node en le comparant avec son père
 * et en l'échangeant avec lui si nécessaire.
 * Le dictionnaire est mis à jour en même temps.
 *
 * Procédure récursive. En descendant, on cherche le premier nœud
 * à corriger qui se trouve dans la position \p position (de la même façon
 * que dans insert_into_subtree). En remontant, on corrige en échangeant
 * avec le père, si besoin.
 *
 * Procédure difficile !
 *
 * @param[in] H
 * @param[in] position
 * @param[in] node
 */
static void tree_heap_update_upwards(struct heap_t * H, unsigned int position, struct tree_node_t * node) {
    struct tree_t * T = H->heap;
    while (position > 0) {
        unsigned int parent_pos = (position - 1) / 2;
        struct tree_node_t * parent = tree_find_node(T, parent_pos);
        struct heap_node_t * n = node->data;
        struct heap_node_t * p = parent->data;
        if (p->key <= n->key){
            break;
		}
        tree_swap_nodes_data(node, parent);

        *(int *)get_dyn_table_data(H->dict, n->dict_position) = parent_pos;
        *(int *)get_dyn_table_data(H->dict, p->dict_position) = position;

        position = parent_pos;
        node = parent;
    }
}
/**
 * Corrige la position du nœud \p node en le comparant avec ses fils
 * et en l'échangeant avec le fils de la plus grande priorité si nécessaire.
 * Le dictionnaire est mis à jour en même temps.
 *
 * Procédure récursive.
 *
 * NB: Le sous-arbre avec racine \p node ne peut pas être vide.
 *
 * @param[in] H
 * @param[in] node
 */
static void tree_heap_update_downwards(struct heap_t * H, struct tree_node_t * node) {
    struct tree_t * T = H->heap;
    unsigned int pos = *(int *)get_dyn_table_data(H->dict, ((struct heap_node_t *)node->data)->dict_position);
    unsigned int size = get_tree_size(T);
    unsigned int left = 2 * pos + 1;
    unsigned int right = 2 * pos + 2;
    if (left >= size){
        return;
	}
    struct tree_node_t * child = tree_find_node(T, left);

    if (right < size) {
        struct tree_node_t * right_node = tree_find_node(T, right);
        if (((struct heap_node_t *)right_node->data)->key < ((struct heap_node_t *)child->data)->key){
            child = right_node;
		}
    }
    struct heap_node_t * n = node->data;
    struct heap_node_t * c = child->data;
    if (n->key <= c->key){
        return;
	}
    tree_swap_nodes_data(node, child);
    *(int *)get_dyn_table_data(H->dict, n->dict_position) = (int)(child == tree_find_node(T, left) ? left : right);
    *(int *)get_dyn_table_data(H->dict, c->dict_position) = pos;
    tree_heap_update_downwards(H, child);
}


unsigned int tree_heap_insert(struct heap_t * H, unsigned long key, void * data) {
    struct tree_t * T = H->heap;
    unsigned int dict_position = get_dyn_table_used(H->dict);
    unsigned int position = get_tree_size(T);
    struct heap_node_t * node = malloc(sizeof(struct heap_node_t));
    node->key = key;
    node->data = data;
    node->dict_position = dict_position;
    int * pos = malloc(sizeof(int));
    *pos = position;
    dyn_table_insert(H->dict, pos);
    tree_insert(T, node);
    tree_heap_update_upwards(H, position, tree_find_node(T, position));
    return dict_position;
}

struct heap_node_t * tree_heap_extract_min(struct heap_t * H) {
    struct tree_t * T = H->heap;
    if (tree_is_empty(T)){
        return NULL;
    }
    struct heap_node_t * min = get_tree_node_data(get_tree_root(T));
    unsigned int last = get_tree_size(T) - 1;
    free(get_dyn_table_data(H->dict, min->dict_position));
    set_dyn_table_data(H->dict, min->dict_position, NULL);
    if (last == 0) {
        tree_remove(T);
        return min;
    }
    struct tree_node_t * last_node = tree_find_node(T, last);
    tree_swap_nodes_data(get_tree_root(T), last_node);
    tree_remove(T);
    struct heap_node_t * root = get_tree_node_data(get_tree_root(T));
    *(int *)get_dyn_table_data(H->dict, root->dict_position) = 0;
    tree_heap_update_downwards(H, get_tree_root(T));
    return min;
}


void tree_heap_increase_priority(struct heap_t * H, unsigned int dict_position, unsigned long newKey){
    struct tree_t * T = H->heap;
    int position = *(int *)get_dyn_table_data(H->dict, dict_position);
    struct tree_node_t * node = tree_find_node(T, position);
    struct heap_node_t * n = node->data;
    unsigned long oldKey = n->key;
    n->key = newKey;
    if (newKey < oldKey){
        tree_heap_update_upwards(H, position, node);
	}
    else if (newKey > oldKey){
        tree_heap_update_downwards(H, node);
	}
}

int tree_heap_is_empty(const void * H) {
    const struct heap_t * heap = H;
    return tree_is_empty(heap->heap);
}


void view_tree_heap(const struct heap_t * H, void (*viewHeapNode)(const void *)){
    view_tree(H->heap, viewHeapNode, 0);
}


void delete_tree_heap(struct heap_t * H, void (*freeHeapNode)(void *)){
    struct tree_t * T = H->heap;
    for (unsigned int i = 0; i < get_tree_size(T); i++) {
        struct heap_node_t * node = get_tree_node_data(tree_find_node(T, i));
        if (freeHeapNode != NULL)
            freeHeapNode(node);
    }
    delete_tree(T, NULL);
    delete_dyn_table(H->dict, free);
    free(H);
}
