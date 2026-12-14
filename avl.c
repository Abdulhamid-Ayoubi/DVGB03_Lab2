/*
Hugo Hagelin
Abdulhamid Ayoubi
*/

//=============================================================================
// avl.c - AVL-tree based on binary search tree (bst.h/bst.c)
//=============================================================================
#include "avl.h"
#include "bt.h"
#define DEBUG 0
//=============================================================================
// local prototypes
//-----------------------------------------------------------------------------
static AVL srr(AVL T);
static AVL slr(AVL T);
static AVL drr(AVL T);
static AVL dlr(AVL T);
//=============================================================================
// Public functions, exported via .h-file
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// avl_add: adds the value val to AVL T in a balanced fashion
//-----------------------------------------------------------------------------

/*

Output matchar avl.txt, därav inget förändras uteffter det. 

*/
AVL avl_add(AVL T, int val)
{
	//DONE
	if(DEBUG)printf("avl_add (%d)\n",val);

	T = bst_add(T, val);
	T = balance(T);

	return T;
}
//-----------------------------------------------------------------------------
// avl_rem: removes the value val from AVL T in a balanced fashion
//-----------------------------------------------------------------------------
AVL avl_rem(AVL T, int val)
{
	//DONE
	if(DEBUG)printf("avl_rem (%d)\n",val);

	T = bst_rem(T, val);
	T = balance(T);

	return T;
}
//-----------------------------------------------------------------------------
// balance: balances the AVL tree T if needed
//-----------------------------------------------------------------------------
AVL balance(AVL T)
{
	//DONE
    if(T == NULL)
        return T;

    int bf = height(get_LC(T)) - height(get_RC(T));

    // Left-heavy
    if(bf > 1)
    {
		//Balance factor
        int child_bf = height(get_LC(get_LC(T))) -
                       height(get_RC(get_LC(T)));

        if(child_bf >= 0)
            return srr(T);
        else
            return drr(T);
    }

    // Right-heavy
    if(bf < -1)
    {
		//Balance factor
        int child_bf = height(get_LC(get_RC(T))) -
                       height(get_RC(get_RC(T)));

        if(child_bf <= 0)
            return slr(T);
        else
            return dlr(T);
    }

    return T;
}
//=============================================================================
// Private functions, for local use only
//-----------------------------------------------------------------------------
static AVL srr(AVL T)
{
	if(DEBUG)printf("srr\n");
	//DONE
	AVL L = get_LC(T);

	set_LC(T,get_RC(L));
	set_RC(L,T);

	return L;
}
static AVL slr(AVL T)
{
	if(DEBUG)printf("slr\n");
	//DONE
	AVL R = get_RC(T);

	set_RC(T,get_LC(R));
	set_LC(R,T);

	return R;
}
static AVL drr(AVL T)
{
	if(DEBUG)printf("drr\n");
	// DONE
	set_LC(T, slr(get_LC(T)));
	return srr(T);
}
static AVL dlr(AVL T)
{
	if(DEBUG)printf("drr\n");
	// DONE
	set_RC(T, srr(get_RC(T)));
	return slr(T);
}