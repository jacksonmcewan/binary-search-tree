
#ifndef bstree_h
#define bstree_h

#include "treenode.h"
#include "errors.h"
#include "iterator.h"

#include <list>

using namespace std;

template <typename T>
class BSTree {

    public:
        BSTree();
        BSTree( const BSTree<T> & );
        ~BSTree();
        Iterator<T> begin() const;
        void clear();
        bool empty() const;
        Iterator<T> end() const;
        Position<T> find( const T & ) const; // throws NoSuchObject
        int height() const;
        void insert( const T & ); // throws DuplicateObject
        const BSTree<T> &operator=( const BSTree<T> & );
        T remove( const T & ); // throws NoSuchObject
        list< Position<T> > preorderToList() const;
        void printPreOrderToList(list < Position<T> > ); // print function to test preOrderToList


  private:
        TreeNode<T> *root; // points to super root (GTM, p. 435)

        int height( TreeNode<T> *node ) const;
        void clear( TreeNode<T> * ); // use a post-order traversal
        TreeNode<T> *copy( TreeNode<T> *node ); // use a post-order traversal
        TreeNode<T> *find( TreeNode<T> *, const T & ) const;
        TreeNode<T> *getMinNode( TreeNode<T> * ) const;
        void insert( TreeNode<T> *, const T & ); // throws DuplicateObject
        void removeNodeWithFewerThanTwoChildren( TreeNode<T> * );
        void removeNodeWithTwoChildren( TreeNode<T> * );
        list< Position<T> > preorderToList( TreeNode<T> * ) const;
    

}; // BSTree<T> class


template <typename T>
BSTree<T>::BSTree() // default constructor
{
    
    root = new TreeNode<T>;

}



template <typename T>
BSTree<T>::BSTree(const BSTree<T> & tree) // copy constructor
{
    
    root = new TreeNode<T>();
    *this = tree;
    
}



template <typename T>
BSTree<T>::~BSTree() // destructor
{
    
    clear();
    delete root;

}



template <typename T>
Iterator<T> BSTree<T>::begin() const // public begin function to reach a tree's smallest node
{
    
    if (empty())
    {
        throw NoSuchObject("ERROR: no object found in begin()\n");
    }
    
    Iterator<T> smallest;
    smallest.v = getMinNode(root->leftPtr); // creates an iterator object and initializes to super root
        
    return smallest;
    
}



template <typename T>
void BSTree<T>::clear() // public clear function
{
   
    if (!empty())
    {
        clear(root->leftPtr);
    }
        
}



template <typename T>
bool BSTree<T>::empty() const // public empty function (is the tree empty?)
{
    
    if (root->leftPtr == nullptr)
    {
        return true;
    }
    
    else
    {
        return false;
    }
    
}



template <typename T>
Iterator<T> BSTree<T>::end() const // public end function to reach a tree's super root
{

    Iterator<T> last;
    last.v = root; // creates an iterator object and initializes to the super root

    return last;
    
}



template <typename T>
Position<T> BSTree<T>::find( const T & toFind) const // public find function
{
        
    if (empty())
    {
        throw NoSuchObject("ERROR: tree is empty");
    }
    
    Position<T> position; // creates position object to return from private fund function
        
    position.node = find(root->leftPtr, toFind);
        
    return position;
    
}



template <typename T>
int BSTree<T>::height() const // public height function
{
    
    if (root->leftPtr != nullptr)
    {
        return height(root->leftPtr);
    }
    
    return 0;
    
}



template <typename T>
void BSTree<T>::insert( const T & toInsert) // public insert function
{
    
    if (empty()) // inserting to an empty tree
    {

        TreeNode<T> *firstNode = new TreeNode<T>;

        firstNode->parent = root;
        root->leftPtr = firstNode;

        firstNode->object = toInsert;

        firstNode->leftPtr = nullptr;
        firstNode->rightPtr = nullptr;

    }
    
    else
    {
        
        insert(root->leftPtr, toInsert);
        
    }

}



template <typename T>
const BSTree<T> &BSTree<T>::operator=( const BSTree<T> &toCopy) // public copy function, overloaded = operator
{

    if (&toCopy != this)
    {
    
        clear(); // clears the global tree, prepared to be copied onto from toCopy
        
        root->leftPtr = copy(toCopy.root->leftPtr);
        root->leftPtr->parent = root;
        
    }
    
    return *this;

}



template <typename T>
T BSTree<T>::remove( const T & toRemove) // public remove function, calls recursive functions
{
            
    if (empty())
    {
        throw NoSuchObject("ERROR: cannot remove, tree is empty\n");
    }
                        
    TreeNode<T> *removeNode = find(root->leftPtr, toRemove);
    
    if (removeNode->rightPtr != nullptr && removeNode->leftPtr != nullptr)
    {
        removeNodeWithTwoChildren(removeNode); // private function
    }
    
    else
    {
        removeNodeWithFewerThanTwoChildren(removeNode); // private function
    }
    
    return toRemove;
    
}



template <typename T>
list< Position<T> > BSTree<T>::preorderToList() const // public function to preorder a tree onto a list
{
    
    list < Position<T> > preorderedList = preorderToList(root->leftPtr);
    
    return preorderedList; // returns a list  of position objects
    
}



template <typename T>
int BSTree<T>::height( TreeNode<T> *getHeight ) const
{
    
    int left = 1;
    int right = 1;
            
    if (getHeight->leftPtr != nullptr)
    {
        left = height(getHeight->leftPtr);
        left++;
    }
    
    if (getHeight->rightPtr != nullptr)
    {
        right = height(getHeight->rightPtr);
        right++;
    }
    
    if (left > right)
    {
        return left++;
    }
    
    else
    {
        return right++;
    }
}



template <typename T>
void BSTree<T>::clear( TreeNode<T> *toClear ) // private clear function, called by overloaded = operator
{
    
    if (toClear != nullptr)
    {
    
        if (toClear->leftPtr != nullptr) // has a left child
        {
            clear(toClear->leftPtr);
        }
        
        if (toClear->rightPtr != nullptr) // has a right child
        {
            clear(toClear->rightPtr);
        }
        
        delete toClear;

    }
    
    root->leftPtr = nullptr;

}



template <typename T>
TreeNode<T> *BSTree<T>::copy( TreeNode<T> *node ) // private copy function (recursive)
{

    if (node == nullptr) // if node does not exist or points to NULL
    {
        return nullptr;
    }
            
    else
    {
                
        TreeNode<T> *tn = new TreeNode<T>;

        tn->object = node->object;

        tn->leftPtr = copy(node->leftPtr);
        tn->rightPtr = copy(node->rightPtr);
                
        if (tn->leftPtr != nullptr) // if there is a left child
        {
            tn->leftPtr->parent = tn;
        }
         
        if (tn->rightPtr != nullptr) // if there is a right child
        {
            tn->rightPtr->parent = tn;
        }
                    
        return tn;

    }
    
}



template <typename T>
TreeNode<T> * BSTree<T>::find( TreeNode<T> *node, const T & obj) const // private find function (recursive)
{
                
    if (node == nullptr)
    {
        throw NoSuchObject("ERROR: object not found");
    }
                
    if (obj == node->object)
    {
        return node;
    }
    
    else if (obj > node->object) // object called is larger than the node's object
    {
        return find(node->rightPtr, obj);
    }
    
    else if (obj < node->object) // object called is smaller than the node's object
    {
        return find(node->leftPtr, obj);
    }
    
    else
    {
        throw NoSuchObject("ERROR: object not found");
    }
    
}



template <typename T>
TreeNode<T> *BSTree<T>::getMinNode( TreeNode<T> * toGet) const // private function to return the smallest node
{
    
    if (toGet->leftPtr != nullptr)
    {
        return getMinNode(toGet->leftPtr);
    }

    else
    {
        return toGet;
    }
    
}



template <typename T>
void BSTree<T>::insert( TreeNode<T> *node, const T & toInsert) // private insert function (recursive)
{
   
    if (toInsert > node->object) // if the inserted object is greater than the object stored at the node
    {

        if (node->rightPtr == nullptr) // there is no right child
        {
            
            TreeNode<T> *newNode;
            newNode = new TreeNode<T>;

            newNode->object = toInsert;

            newNode->parent = node;
            node->rightPtr = newNode;

        }
        
        else if (toInsert == node->rightPtr->object)
        {
            throw DuplicateObject("ERROR: duplicate object!");
        }

        else // recursion
        {
            insert(node->rightPtr, toInsert);
        }

    }

    else // toInsert is smaller than than the object stored at the the specific node
    {

        if (node->leftPtr == nullptr) // there is no left child
        {

            TreeNode<T> *newNode;
            newNode = new TreeNode<T>;

            newNode->object = toInsert;

            node->leftPtr = newNode;
            newNode->parent = node;
            
        }
        
        else if (toInsert == node->leftPtr->object)
        {
            throw DuplicateObject("ERROR: duplicate object!");
        }

        else // recursion
        {
            insert(node->leftPtr, toInsert);
        }

    }


}



template <typename T>
void BSTree<T>::removeNodeWithFewerThanTwoChildren( TreeNode<T> * toRemove) // private function to remove a node with zero or one child(ren)
{
                    
    if (toRemove->leftPtr == nullptr && toRemove->rightPtr == nullptr) // no children
    {
                
        if (toRemove->parent->leftPtr == toRemove) // toRemove is on the left of parent
        {
            
            toRemove->parent->leftPtr = nullptr;
            delete toRemove;
            
        }
        
        else // toRemove is on the right of parent
        {

            toRemove->parent->rightPtr = nullptr;
            delete toRemove;

        }
    }

    
    else if (toRemove->parent->leftPtr == toRemove) // one child, toRemove is on the left of parent
    {
        
        if (toRemove->leftPtr != nullptr) // child is on the left
        {
            
            toRemove->leftPtr->parent = toRemove->parent;
            toRemove->parent->leftPtr = toRemove->leftPtr;
            delete toRemove;

        }
        
        else // child is on the right
        {
            
            toRemove->rightPtr->parent = toRemove->parent;
            toRemove->parent->leftPtr = toRemove->rightPtr;
            delete toRemove;

        }
        

    }
    
    else if (toRemove->parent->rightPtr == toRemove)// one child, toRemove is on the right of parent
    {
        
        if (toRemove->leftPtr != nullptr) // child is on the left
        {
            toRemove->leftPtr->parent = toRemove->parent;
            toRemove->parent->rightPtr = toRemove->leftPtr;
            delete toRemove;

        }
        
        else // child is on the right
        {
            toRemove->rightPtr->parent = toRemove->parent;
            toRemove->parent->rightPtr = toRemove->rightPtr;
            delete toRemove;
            
        }
    }
    
    else
    {
        throw NoSuchObject("ERROR: node not found for removal\n");
    }
    
}



template <typename T>
void BSTree<T>::removeNodeWithTwoChildren( TreeNode<T> * toRemove) // private function to remove node with two children
{

    TreeNode<T> *smallestNode = getMinNode(toRemove->rightPtr);

    if (toRemove == toRemove->parent->leftPtr) // toRemove is on the left side of its parent
    {

        if (toRemove->parent->parent == nullptr) // removes the root (first element)
        {

            root->leftPtr = smallestNode;

            if (toRemove->rightPtr == smallestNode)
            {

                smallestNode->parent = root;
                toRemove->leftPtr->parent = smallestNode;
                smallestNode->leftPtr = toRemove->leftPtr;

                delete toRemove;

            }

            else
            {

                smallestNode->parent->leftPtr = nullptr;
                smallestNode->parent = root;

                toRemove->leftPtr->parent = smallestNode;
                toRemove->rightPtr->parent = smallestNode;

                smallestNode->leftPtr = toRemove->leftPtr;
                smallestNode->rightPtr = toRemove->rightPtr;

                delete toRemove;

            }

        }

        else if (smallestNode->parent == toRemove) // if the remove node is the last node before the smallest
        {

            toRemove->parent->leftPtr = smallestNode;
            smallestNode->parent = toRemove->parent;

            toRemove->leftPtr->parent = smallestNode;

            smallestNode->leftPtr = toRemove->leftPtr;
            smallestNode->rightPtr = nullptr;

            delete toRemove;


        }

        else
        {

            toRemove->parent->leftPtr = smallestNode;

            smallestNode->parent->leftPtr = nullptr;
            smallestNode->parent = toRemove->parent;

            toRemove->leftPtr->parent = smallestNode;
            toRemove->rightPtr->parent = smallestNode;

            smallestNode->leftPtr = toRemove->leftPtr;
            smallestNode->rightPtr = toRemove->rightPtr;

            delete toRemove;


        }

    }

    else // toRemove is on the right side of its parent
    {

        if (smallestNode->parent == toRemove) // if the remove node is the last node before the smallest
        {

            toRemove->parent->rightPtr = smallestNode;
            smallestNode->parent = toRemove->parent;

            toRemove->leftPtr->parent = smallestNode;

            smallestNode->leftPtr = toRemove->leftPtr;
            smallestNode->rightPtr = nullptr;

            delete toRemove;

        }


        else
        {

            toRemove->parent->rightPtr = smallestNode;

            smallestNode->parent->leftPtr = nullptr;
            smallestNode->parent = toRemove->parent;

            toRemove->leftPtr->parent = smallestNode;
            toRemove->rightPtr->parent = smallestNode;

            smallestNode->leftPtr = toRemove->leftPtr;
            smallestNode->rightPtr = toRemove->rightPtr;

            delete toRemove;


        }

    }

}



template <typename T>
list< Position<T> > BSTree<T>::preorderToList( TreeNode<T> *putNode ) const // private function to preoder nodes onto a list
{
    
    list < Position<T> > returnList; // makes a list of position objects to be accessed from main
        
    if (putNode != nullptr)
    {
                
        Position<T> newPos;
        newPos.node = putNode;
        
        returnList.push_back(newPos); // "visits" the node - pushes position node onto the list to be returned
        
        returnList.splice(returnList.end(), preorderToList(putNode->leftPtr)); // recursively calls for left pointer
        returnList.splice(returnList.end(), preorderToList(putNode->rightPtr)); // recursively calls for right pointer

    }
    
    return returnList;
    
}



template <typename T>
void BSTree<T>::printPreOrderToList(list < Position<T> > preOrderList) // print list
{

    for ( Position<T> i : preOrderList )
    {
        cout << *i << endl;
    }

}


#endif /* bstree_h */
