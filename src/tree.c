#include "tree.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>

#include "util.h"

/********************************************************************
 * tree_node_t
 ********************************************************************/

/**
 * Construit et initialise un nouveau noeud d'un arbre binaire.
 * Le paramètre \p data correspond à la donnée à affecter au nouveau nœud.
 *
 * @param[in] data
 * @return le nouveau nœud créé
 */
static struct tree_node_t * new_tree_node(void * data) {
	struct tree_node_t * node =malloc(sizeof(struct tree_node_t));
    assert(node);
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void * get_tree_node_data(const struct tree_node_t * node) {
	assert(node);
    return node->data;
}

struct tree_node_t * get_left(const struct tree_node_t * node) {
	assert(node);
    return node->left;
}

struct tree_node_t * get_right(const struct tree_node_t * node) {
	assert(node);
    return node->right;
}

void set_tree_node_data(struct tree_node_t * node, void * newData) {
	assert(node);
    node->data = newData;
}

void set_left(struct tree_node_t * node, struct tree_node_t * newLeft) {
	assert(node);
    node->left = newLeft;
}

void set_right(struct tree_node_t * node, struct tree_node_t * newRight) {
	assert(node);
    node->right = newRight;
}

/********************************************************************
 * tree_t (Complete Binary Tree)
 ********************************************************************/

struct tree_t * new_tree() {
    struct tree_t * T = malloc(sizeof(struct tree_t));
    assert(T);
    T->root = NULL;
    T->size = 0;
    return T;
}

int tree_is_empty(const struct tree_t * T) {
	assert(T);
    if(T->root==NULL){
		return 1;
	}
	return 0;
}


unsigned int get_tree_size(const struct tree_t * T) {
	assert(T);
    return T->size;
}

struct tree_node_t * get_tree_root(const struct tree_t * T) {
	assert(T);
    return T->root;
}

void increase_tree_size(struct tree_t * T) {
	assert(T);
	++T->size;
}

void decrease_tree_size(struct tree_t * T) {
	assert(T);
	assert(T->size > 0);
	--T->size;
}

void set_tree_root(struct tree_t * T, struct tree_node_t * newRoot) {
	assert(T);
    T->root = newRoot;
}
/**
 * Libère récursivement le sous-arbre raciné au nœud \p node.
 * Dans le cas où le pointeur de fonction \p freeData n'est pas NULL,
 * la mémoire de la donnée du nœud actuel est aussi libérée.
 * NB : procédure récursive.
 */
static void free_subtree(struct tree_node_t * node, void (*freeData)(void *)) {
	if (node == NULL)
		return;
	free_subtree(get_left(node), freeData);
	free_subtree(get_right(node), freeData);
	if (freeData != NULL)
		freeData(get_tree_node_data(node));
	free(node);
}

/**
 * NB : Utilisez la procédure récursive free_subtree.
 */
void delete_tree(struct tree_t * T, void (*freeData)(void *)) {
	assert(T);
	free_subtree(get_tree_root(T), freeData);
	free(T);
}

/**
 * Parcours préfixé : le nœud, puis la gauche, puis la droite.
 */
static void view_preorder(const struct tree_node_t * node, void (*viewData)(const void *)) {
	if (node == NULL)
		return;
	viewData(get_tree_node_data(node));
	view_preorder(get_left(node), viewData);
	view_preorder(get_right(node), viewData);
}

/**
 * Parcours infixé : la gauche, puis le nœud, puis la droite.
 */
static void view_inorder(const struct tree_node_t * node, void (*viewData)(const void *)) {
	if (node == NULL)
		return;
	view_inorder(get_left(node), viewData);
	viewData(get_tree_node_data(node));
	view_inorder(get_right(node), viewData);
}

/**
 * Parcours post-fixé : la gauche, puis la droite, puis le nœud.
 */
static void view_postorder(const struct tree_node_t * node, void (*viewData)(const void *)) {
	if (node == NULL)
		return;
	view_postorder(get_left(node), viewData);
	view_postorder(get_right(node), viewData);
	viewData(get_tree_node_data(node));
}

/**
 * Rappel : order = 0 (view_preorder), 1 (view_postorder), 2 (view_inorder)
 */
void view_tree(const struct tree_t * T, void (*viewData)(const void *), int order) {
	assert(T);
	assert(viewData);
	if (order == 0)
		view_preorder(get_tree_root(T), viewData);
	else if (order == 1)
		view_postorder(get_tree_root(T), viewData);
	else if (order == 2)
		view_inorder(get_tree_root(T), viewData);
}

/**
 * Fonction auxiliaire : depuis la racine, dit de quel côté descendre pour atteindre
 * \p position (> 0), et transforme \p position pour qu'elle soit relative à ce fils.
 *
 * @param[in,out] position
 * @return 1 s'il faut aller à gauche, 0 s'il faut aller à droite
 */
static int go_left(unsigned int * position) {
	// largeur = nombre de places dans le niveau où se trouve position (1, 2, 4, 8...)
	unsigned int largeur = 1;
	while (*position >= 2 * largeur - 1)
		largeur = largeur * 2;

	// rang = place dans ce niveau, en partant de la gauche (0, 1, 2...)
	unsigned int rang = *position - (largeur - 1);

	if (rang < largeur / 2) { // première moitié du niveau : à gauche
		*position = largeur / 2 - 1 + rang;
		return 1;
	}
	*position = rang - 1; // deuxième moitié : à droite
	return 0;
}

/**
 * Insère récursivement un nouveau nœud de donnée \p data
 * dans le sous-arbre raciné au nœud \p node, à la position \p position
 * (par rapport à \p node).
 *
 * @return le nœud \p node mis à jour
 */
static struct tree_node_t * insert_into_subtree(struct tree_node_t * node, unsigned int position, void * data) {
	if (node == NULL)
		return new_tree_node(data);
	if (go_left(&position))
		set_left(node, insert_into_subtree(get_left(node), position, data));
	else
		set_right(node, insert_into_subtree(get_right(node), position, data));
	return node;
}

/**
 * NB : Utilisez la fonction récursive insert_into_subtree afin de lancer l'insertion.
 */
void tree_insert(struct tree_t * T, void * data) {
	assert(T);
	set_tree_root(T, insert_into_subtree(get_tree_root(T), get_tree_size(T), data));
	increase_tree_size(T);
}

/**
 * Supprime récursivement le nœud à la position \p position (par rapport à \p node).
 * La mémoire du nœud est libérée, mais pas sa donnée, qui est restituée dans \p data.
 *
 * @return le nœud \p node mis à jour
 */
static struct tree_node_t * remove_from_subtree(struct tree_node_t * node, unsigned int position, void ** data) {
	assert(node);
	if (position == 0) {
		*data = get_tree_node_data(node);
		free(node);
		return NULL;
	}
	if (go_left(&position))
		set_left(node, remove_from_subtree(get_left(node), position, data));
	else
		set_right(node, remove_from_subtree(get_right(node), position, data));
	return node;
}

/**
 * NB : Utilisez la fonction récursive remove_from_subtree afin de lancer la suppression.
 */
void * tree_remove(struct tree_t * T) {
	assert(!tree_is_empty(T));
	void * data = NULL;
	set_tree_root(T, remove_from_subtree(get_tree_root(T), get_tree_size(T) - 1, &data));
	decrease_tree_size(T);
	return data;
}

/**
 * Restitue récursivement le nœud qui se trouve à \p position (par rapport à \p node).
 */
static struct tree_node_t * get_tree_node_at_position(struct tree_node_t * node, unsigned int position) {
	assert(node);
	if (position == 0)
		return node;
	if (go_left(&position))
		return get_tree_node_at_position(get_left(node), position);
	return get_tree_node_at_position(get_right(node), position);
}

/**
 * NB : Utilisez la fonction récursive get_tree_node_at_position afin de lancer la recherche.
 */
struct tree_node_t * tree_find_node(struct tree_t * T, unsigned int position) {
	assert(position < get_tree_size(T));
	return get_tree_node_at_position(get_tree_root(T), position);
}

void tree_swap_nodes_data(struct tree_node_t * node1, struct tree_node_t * node2) {
	void * temp = get_tree_node_data(node1);
	set_tree_node_data(node1, get_tree_node_data(node2));
	set_tree_node_data(node2, temp);
}