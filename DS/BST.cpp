#include <iostream>
#include <queue>
#ifndef MyBST_h
#define MyBST_h

using namespace std;

template <typename DataType>
class BST
{
public:
    BST();
    bool empty() const;
    bool search(const DataType & item) const;
    void insert(const DataType & item);
    void remove(const DataType & item);
    void inorder(ostream & out) const;
    void preorder(ostream & out) const;
    void postorder(ostream & out) const;
    void levelOrder(ostream & out) const;

private:
    class BinNode
    {
    public:
        DataType data;
        BinNode * left;
        BinNode * right;

        BinNode()
        : left(0), right(0)
        {}

        BinNode(DataType item)
        : data(item), left(0), right(0)
        {}
    };

    typedef BinNode * BinNodePointer;

    void search2(const DataType & item, bool & found,
                 BinNodePointer & locptr, BinNodePointer & parent) const;
    void inorderAux(ostream & out,
                    BST<DataType>::BinNodePointer subtreePtr) const;
    void preorderAux(ostream & out,
                     BST<DataType>::BinNodePointer subtreeRoot) const;
    void postorderAux(ostream & out,
                      BST<DataType>::BinNodePointer subtreeRoot) const;

    inline bool SearchReq(const DataType& item) const;
    bool SearchReqAux(BinNodePointer SubtreeRoot, const DataType& item) const;

    inline void insertReq(const DataType& item);
    void insertReqAux(BinNodePointer & SubtreeRoot, const DataType& item);

    BinNodePointer myRoot;
};

//-------------- Definition of constructor --------------------------------------------------
template <typename DataType>
inline BST<DataType>::BST()
: myRoot(0)
{}

//------------- Definition of empty() --------------------------------------------------------
template <typename DataType>
inline bool BST<DataType>::empty() const
{
    return myRoot == 0;
}

//------------- Definition of search() ---------------------------------------------------------
template <typename DataType>
bool BST<DataType>::search(const DataType & item) const
{
    BinNodePointer locptr = myRoot;
    while (locptr != 0)
    {
        if (item < locptr->data)
            locptr = locptr->left;
        else if (item > locptr->data)
            locptr = locptr->right;
        else
            return true;
    }
    return false;
}

//------------------ Definition of insert() --------------------------------------------------------
template <typename DataType>
inline void BST<DataType>::insert(const DataType & item)
{
    BinNodePointer locptr = myRoot, parent = 0;
    bool found = false;

    while (!found && locptr != 0)
    {
        parent = locptr;
        if (item < locptr->data)
            locptr = locptr->left;
        else if (item > locptr->data)
            locptr = locptr->right;
        else
            found = true;
    }

    if (!found)
    {
        locptr = new BinNode(item);
        if (parent == 0)
            myRoot = locptr;
        else if (item < parent->data)
            parent->left = locptr;
        else
            parent->right = locptr;
    }
    else
        cerr << "Item already in the tree\n";
}

//-------------- Definition of search2() ------------------------------------------------------
template <typename DataType>
void BST<DataType>::search2(const DataType & item, bool & found,
                            BST<DataType>::BinNodePointer & locptr,
                            BST<DataType>::BinNodePointer & parent) const
{
    locptr = myRoot;
    parent = 0;
    found = false;

    while (!found && locptr != 0)
    {
        if (item < locptr->data)
        {
            parent = locptr;
            locptr = locptr->left;
        }
        else if (item > locptr->data)
        {
            parent = locptr;
            locptr = locptr->right;
        }
        else
            found = true;
    }
}

//---------------- Definition of remove() -----------------------------------------------
template <typename DataType>
void BST<DataType>::remove(const DataType & item)
{
    bool found;
    BinNodePointer x, parent;
    search2(item, found, x, parent);

    if (!found)
    {
        cerr << "Item not in the BST\n";
        return;
    }

    if (x->left != 0 && x->right != 0)
    {
        BinNodePointer xSucc = x->right;
        parent = x;
        while (xSucc->left != 0)
        {
            parent = xSucc;
            xSucc = xSucc->left;
        }
        x->data = xSucc->data;
        x = xSucc;
    }

    BinNodePointer subtree = x->left;
    if (subtree == 0)
        subtree = x->right;

    if (parent == 0)
        myRoot = subtree;
    else if (parent->left == x)
        parent->left = subtree;
    else
        parent->right = subtree;

    delete x;
}

//------------ Definition of inorder() --------------------------------------------------------
template <typename DataType>
inline void BST<DataType>::inorder(ostream & out) const
{
    inorderAux(out, myRoot);
}

//--- Definition of inorderAux()
template <typename DataType>
void BST<DataType>::inorderAux(ostream & out,
                               BST<DataType>::BinNodePointer subtreeRoot) const
{
    if (subtreeRoot != 0)
    {
        inorderAux(out, subtreeRoot->left);
        out << subtreeRoot->data << "  ";
        inorderAux(out, subtreeRoot->right);
    }
}

//------------ Definition of preorder() -------------------------------------------------------
template <typename DataType>
void BST<DataType>::preorder(ostream & out) const
{
    preorderAux(out, myRoot);
}

//--- Definition of preorderAux()
template <typename DataType>
void BST<DataType>::preorderAux(ostream & out,
                                BST<DataType>::BinNodePointer subtreeRoot) const
{
    if (subtreeRoot != 0)
    {
        out << subtreeRoot->data << "  ";
        preorderAux(out, subtreeRoot->left);
        preorderAux(out, subtreeRoot->right);
    }
}

//------------ Definition of postorder() ------------------------------------------------------
template <typename DataType>
void BST<DataType>::postorder(ostream & out) const
{
    postorderAux(out, myRoot);
}

//--- Definition of postorderAux()
template <typename DataType>
void BST<DataType>::postorderAux(ostream & out,
                                 BST<DataType>::BinNodePointer subtreeRoot) const
{
    if (subtreeRoot != 0)
    {
        postorderAux(out, subtreeRoot->left);
        postorderAux(out, subtreeRoot->right);
        out << subtreeRoot->data << "  ";
    }
}

//------------ Definition of levelOrder() -----------------------------------------------------
template <typename DataType>
void BST<DataType>::levelOrder(ostream & out) const
{
    if (myRoot == 0)
        return;

    queue<BinNodePointer> q;
    q.push(myRoot);

    while (!q.empty())
    {
        BinNodePointer curr = q.front();
        q.pop();
        out << curr->data << "  ";

        if (curr->left != 0)
            q.push(curr->left);
        if (curr->right != 0)
            q.push(curr->right);
    }
}

//------------ Definition of SearchReq -------------------------------------
template <typename DataType>
inline bool BST<DataType>::SearchReq(const DataType & item) const
{
    return SearchReqAux(myRoot, item);
}

//----------- Definition of SearchReqAux -------------------------------------
template <typename DataType>
bool BST<DataType>::SearchReqAux(BST<DataType>::BinNodePointer SubtreeRoot, const DataType& item) const
{
    if (SubtreeRoot == 0)
        return false;
    if (item < SubtreeRoot->data)
        return SearchReqAux(SubtreeRoot->left, item);
    if (item > SubtreeRoot->data)
        return SearchReqAux(SubtreeRoot->right, item);
    return true;
}

//--------- Definition of insertReq --------------------------------------------
template <typename DataType>
void BST<DataType>::insertReq(const DataType & item)
{
    insertReqAux(myRoot, item);
}

//--------- Definition of insertReqAux ------------------------------------------
template <typename DataType>
void BST<DataType>::insertReqAux(BST<DataType>::BinNodePointer &SubtreeRoot, const DataType& item)
{
    if (SubtreeRoot == 0)
        SubtreeRoot = new BinNode(item);
    else if (item < SubtreeRoot->data)
        insertReqAux(SubtreeRoot->left, item);
    else if (item > SubtreeRoot->data)
        insertReqAux(SubtreeRoot->right, item);
    else
        cerr << "Item already in the tree\n";
}