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
 * 
 * @param[in] node 
 * @param[in] freeData 
 */
static void free_subtree(struct tree_node_t * node, void (*freeData)(void *)) {
	assert(node);
    free_subtree(node->left, freeData);
    free_subtree(node->right, freeData);

    if (freeData != NULL && node->data != NULL) {
        freeData(node->data);
    }
    free(node);
}
	

/**
 * NB : Utilisez la procédure récursive free_subtree.
 */
void delete_tree(struct tree_t * T, void (*freeData)(void *)) {
	assert(T);
    free_subtree(T->root, freeData);
    free(T);
}

/**
 * Affiche les éléments du sous-arbre raciné au nœud \p node
 * en réalisant un parcours préfixé.
 * Les données de chaque nœud sont afficher en utilisant le
 * pointer de fonction \p viewData.
 * 
 * @param[in] node 
 * @param[in] viewData 
 */
static void view_preorder(const struct tree_node_t * node, void (*viewData)(const void *)) {
	assert(viewData);
    assert(node);
    viewData(node->data);
    view_preorder(node->left, viewData);
    view_preorder(node->right, viewData);
}

/**
 * Affiche les éléments du sous-arbre raciné au nœud \p node
 * en réalisant un parcours infixé.
 * Les données de chaque nœud sont afficher en utilisant le
 * pointer de fonction \p viewData.
 * 
 * @param[in] node 
 * @param[in] viewData 
 */
static void view_inorder(const struct tree_node_t * node, void (*viewData)(const void *)) {
	assert(viewData);
	assert(node);
	view_inorder(node->left, viewData);
    viewData(node->data);
    view_inorder(node->right, viewData);
}

/**
 * Affiche les éléments du sous-arbre raciné au nœud \p node
 * en réalisant un parcours post-fixé.
 * Les données de chaque nœud sont afficher en utilisant le
 * pointer de fonction \p viewData.
 * 
 * @param[in] node 
 * @param[in] viewData 
 */
static void view_postorder(const struct tree_node_t * node, void (*viewData)(const void *)) {
	assert(viewData);
    assert(viewData);
    view_postorder(node->left, viewData);
    view_postorder(node->right, viewData);
    viewData(node->data);
}

static void view_level_order(const struct tree_node_t * node, void (*viewData)(const void *), int level) {
    assert(node);
    if (level == 0){
        viewData(node->data);
        return;
    }

    view_level_order(node->left, viewData, level - 1);
    view_level_order(node->right, viewData, level - 1);
}

/**
 * NB : Utilisez les procédures récursives view_preorder, view_inorder et view_postorder.
 * Rappel : order = 0 (view_preorder), 1 (view_postorder), 2 (view_inorder)
 */
void view_tree(const struct tree_t * T, void (*viewData)(const void *), int order) {
	assert(T);
    assert(viewData);

    if (order == 0){
        view_preorder(T->root, viewData);
    } else if (order == 1){
        view_postorder(T->root, viewData);
    } else if (order == 2) {
        view_inorder(T->root, viewData);
    }
}

/**
 * Insère récursivement un nouveau nœud de donnée \p data
 * dans le sous-arbre raciné au nœud \p node.
 * La position (par rapport à la racine \p node) où le nouveau nœud
 * va être insérer est indiquée par le paramètre \p position
 * (voir la figure ci-dessous pour la définition de la position d'un sous-arbre).
 *  
 *          0
 *       /     \
 *      1       2
 *     / \     / \
 *    3   4   5   6
 *   / \
 *  7  ...
 * 
 * @param[in] node
 * @param[in] position
 * @param[in] data
 * @return le nœud \p node mis à jour
 */
static struct tree_node_t * insert_into_subtree(struct tree_node_t * node, unsigned int position, void * data){
    assert(position >= 0);
    if (node == NULL){
        struct tree_node_t * newNode =malloc(sizeof(struct tree_node_t));
        assert(newNode);
        newNode->data = data;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if (position % 2 == 1){
        node->left = insert_into_subtree(node->left,(position - 1)/2, data);
    }
    else{
        node->right = insert_into_subtree(node->right, (position - 2)/2, data);
    }
    return node;
}

/**
 * NB : Utilisez la fonction récursive insert_into_subtree afin de lancer l'insertion.
 */
void tree_insert(struct tree_t * T, void* data){
    assert(T);
    T->root = insert_into_subtree(T->root,T->size,data);
    T->size++;
}



/**
 * Supprime récursivement le dernier nœud du sous-arbre raciné au nœud \p node.
 * La position (par rapport à la racine \p node) du nœud à supprimer
 * est indiquée par le paramètre \p position
 * (voir la figure ci-dessous pour la définition de la position d'un sous-arbre).
 * La mémoire du dernier nœud est libérée mais pas la mémoire de sa donnée qui est restituée.
 *  
 *          0
 *       /     \
 *      1       2
 *     / \     / \
 *    3   4   5   6
 *   / \
 *  7  ...
 * 
 * @param[in] node
 * @param[in] position
 * @param[out] data
 * @return le nœud \p node mis à jour
 */
static struct tree_node_t * remove_from_subtree(struct tree_node_t * node, unsigned int position, void** data){
    assert(node);
    if (position == 0){
        *data = node->data;
        free(node);
        return NULL;
    }

    if (position % 2 == 1){
        node->left = remove_from_subtree(node->left, (position - 1) / 2, data);
    }
    else{
        node->right = remove_from_subtree(node->right, (position - 2) / 2, data);
    }
    return node;
}

/**
 * NB : Utilisez la fonction récursive remove_from_subtree afin de lancer la suppression.
 */
void * tree_remove(struct tree_t * T) {
    assert(T);
    assert(T->size > 0);
    void * data = NULL;
    T->root = remove_from_subtree(T->root, T->size - 1, &data);
    T->size--;
    return data;
}

/**
 * Restitue récursivement le nœud du sous-arbre raciné au nœud \p node
 * qui se trouve à \p position.
 * Cette position est définie par rapport à la racine \p node
 * (voir la figure ci-dessous pour la définition de la position d'un sous-arbre).
 *  
 *          0
 *       /     \
 *      1       2
 *     / \     / \
 *    3   4   5   6
 *   / \
 *  7  ...
 * 
 * @param node
 * @param position
 * @return le dernier nœud de l'arbre
 */
static struct tree_node_t * get_tree_node_at_position(struct tree_node_t * node, unsigned int position)  {
    assert(node);
    if (position == 0) {
        return node;
    }

    if (position % 2 == 1) {
        return get_tree_node_at_position(node->left, (position - 1) / 2);
    }
    else {
        return get_tree_node_at_position(node->right, (position - 2) / 2);
    }
}// PAS SUR DE CELLE LA C CELLE DE GIBRIL

/**
 * NB : Utilisez la fonction récursive get_tree_node_at_position afin de lancer la recherche.
 */
struct tree_node_t * tree_find_node(struct tree_t * T, unsigned int position) {
    assert(T);
    assert(position < T->size);
    return get_tree_node_at_position(T->root, position);
}


void tree_swap_nodes_data(struct tree_node_t * node1, struct tree_node_t * node2) {
    assert(node1);
    assert(node2);
    void * temp = node1->data;
    node1->data = node2->data;
    node2->data = temp;
}