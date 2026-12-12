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
static void _bst_rem(BST T, int val);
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
	// TODO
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
BST bst_rem(BST T, int val)
{
	// TODO
	if(!is_member(T, val)){
		return T;
	}
	else{ // den finns, avverka
			_bst_rem(T,val);
			return T;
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
	

static void _bst_rem(BST T, int val){
	int cval = get_val(T);
	if(cval==val){
		set_val(T, -42);
	}
	else if(cval<val) _bst_rem(get_LC(T), val);
	else _bst_rem(get_RC(T), val);
}
