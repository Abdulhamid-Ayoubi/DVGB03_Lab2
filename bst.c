//=============================================================================
// bst.c - binary search tree, based on binary tree (bt.h/bt.c)
//=============================================================================
#include "global.h"
#include "bst.h"

//-----------------------------------------------------------------------------
// local function prototypes
//-----------------------------------------------------------------------------
static void _preorder(BST T, int* pos, int* a);
static void _postorder(BST T, int* pos, int* a);
static void _inorder(BST T, int* pos, int* a);
static void _bfs(BST T, int pos, int* a,int max);
static bool _bst_remover(BST T, int val, BST parent, int last_direction);
static BST low_node(BST T);
//-----------------------------------------------------------------------------
// public functions, exported through bst.h
//-----------------------------------------------------------------------------
// new_BST: creates a new BST
BST new_BST(int val)
{
	return new_BT(val);
}
//-----------------------------------------------------------------------------
// bst_add: adds the value v to the BST T (unless duplicate)
//-----------------------------------------------------------------------------
BST bst_add(BST T, int v)
{
	return	!T            	?	new_BST(v)                            :
		v < get_val(T)	?	cons(add(get_LC(T), v), T, get_RC(T)) :
		v > get_val(T)	?	cons(get_LC(T), T, add(get_RC(T), v)) :
		/* duplicate */		T;
}

//-----------------------------------------------------------------------------
// preorder: puts the BST T values into array a in preorder
//-----------------------------------------------------------------------------
//   2                    2
//  / \	--> [2,1,3]      / \  --> [2,3].  [1,2,3,4,5,6,7] [4,3,5,2,6,1,7]
// 1  3                 *  3
//-----------------------------------------------------------------------------
void preorder(BST T, int* a)
{
	int pos = 0;
	_preorder(T, &pos, a);
}
//-----------------------------------------------------------------------------
// inorder: puts the BST T values into array a in inorder
//-----------------------------------------------------------------------------
//   2                    2
//  / \	--> [1,2,3]      / \  --> [2,3]
// 1  3                 *  3
//-----------------------------------------------------------------------------
void inorder(BST T, int* a)
{
	// DONE
	int pos = 0;
	_inorder(T, &pos, a);
}
//-----------------------------------------------------------------------------
// postorder: puts the BST T values into array a in postorder
//-----------------------------------------------------------------------------
//   2                    2
//  / \	--> [1,3,2]      / \  --> [3,2]
// 1  3                 *  3
//-----------------------------------------------------------------------------
void postorder(BST T, int* a)
{
	// DONE
	int pos = 0;
	_postorder(T, &pos, a);
}
//-----------------------------------------------------------------------------
// bfs: puts the BST T values into array a in bfs-order, non-nodes
// are indicated by X, as defined in global.h
//-----------------------------------------------------------------------------
//   2                    2
//  / \	--> [2,1,3]      / \  --> [2,X,3]
// 1  3                 *  3
//-----------------------------------------------------------------------------
void bfs(BST T, int* a, int max)
{
	// DONE
	for(int i=0;i<max;i++){
		a[i]=X;
	}
	int pos = 0;
	_bfs(T, pos, a, max);

}
//-----------------------------------------------------------------------------
// is_member: checks if value val is member of BST T
//-----------------------------------------------------------------------------
bool is_member(BST T, int val)
{
	// DONE
	if (!T)return 	false;
	if( val == get_val(T))return true;
	if( val < get_val(T))return is_member(get_LC(T), val);
	else return is_member(get_RC(T), val);

}
//-----------------------------------------------------------------------------
// bst_rem: removes the value val from the BST (if it exists)
//-----------------------------------------------------------------------------
BST bst_rem(BST T, int val){
	// DONE
	if(!is_member(T, val) || T==NULL){
		return T;
	}
	
	else{ // den finns, avverka
			/*
			Steg 1
			gå igenom träd tills nod hittad, ta alltid med parent
			
			*/
			bool action = _bst_remover(T, val, T, 2);
			if(action == false) return NULL;
			else return T;
			

	}
}

//-----------------------------------------------------------------------------
// height: returns height of BST T
//-----------------------------------------------------------------------------
int height(BST T)
{
	// DONE
	if(!T)return false;
	int L=height(get_LC(T));
	int R=height(get_RC(T));
	if(L>R)return L+1;
	else return R+1;
}
//-----------------------------------------------------------------------------
// size: returns size of BST T
//-----------------------------------------------------------------------------
int size(BST T)
{
	// DONE
	if(!T)return false;
	return 1 + size(get_LC(T)) + size(get_RC(T));
}
//-----------------------------------------------------------------------------
// private helper functions, not exported
//-----------------------------------------------------------------------------
static void _preorder(BST T, int* pos, int* a)
{
	if (T)
	{
		a[(*pos)++] = get_val(T);
		_preorder(get_LC(T), pos, a);
		_preorder(get_RC(T), pos, a);
	}
}

static void _postorder(BST T, int* pos, int* a)
{
	if (T)
	{
		_postorder(get_LC(T), pos, a);
		_postorder(get_RC(T), pos, a);
		a[(*pos)++] = get_val(T);
	}
}

static void _inorder(BST T, int* pos, int* a)
{
	if (T)
	{
		_inorder(get_LC(T), pos, a);
		a[(*pos)++] = get_val(T);
		_inorder(get_RC(T), pos, a);
		
	}
}

static void _bfs(BST T, int pos, int* a,int max)
{
	// max är antal noder i träd. 2^nivåer
	
	if (T && pos<max)
	{
		a[pos]=get_val(T);
		_bfs(get_LC(T),2*pos + 1, a, max);
		_bfs(get_RC(T),2*pos + 2, a,max);
	}

}
	
static BST low_node(BST T){
    T = get_RC(T);                 // ett steg höger
    while(get_LC(T) != NULL){      // sedan vänster så länge det går
        T = get_LC(T);
    }
    return T;
}
static bool _bst_remover(BST T, int val, BST parent, int last_direction){
	// last_direction = 0 => vänster  1 => höger 2=>null
	if(get_val(T)==val){ // root node
		if(get_LC(T) == NULL && get_RC(T)==NULL){
			if(last_direction == 2){ // root är löv => ta bort träd helt
				printf("IF SATSEN KÖRDES\n");
				return false;
			}
			else{
				switch(last_direction){
					case 0: // vänster
						set_LC(parent, NULL);
						break;
					case 1: // höger
						set_RC(parent, NULL);
						break;
					default:
						break;
						
				}

			}
		}
		else if(get_LC(T) != NULL && get_RC(T) == NULL){ // endast ett vbarn
			
			int temp = get_val(get_LC(T));
			_bst_remover(T, temp, T, 0);
			set_val(T, temp);
		}
		else if(get_RC(T) != NULL && get_LC(T) == NULL){ // endast ett hbarn
			// rc ska bli roten
			
			int temp = get_val(get_RC(T));
			_bst_remover(T, temp, parent, last_direction);
			set_val(T, temp);
			
		}

		else{
			// två barn
			BST temp = low_node(T);
			int new_val = get_val(temp);

			/*set_RC(temp, get_RC(T));
			set_LC(temp, get_LC(T));*/

			_bst_remover(get_RC(T), new_val, T, 1);
			set_val(T, new_val);
		}

	}
	else if(val > get_val(T)){ 
		// höger
		_bst_remover(get_RC(T), val, T, 1);
	}
	else if(val < get_val(T)){ 
		// höger
		_bst_remover(get_LC(T), val, T, 0);
	}
	return true;
}