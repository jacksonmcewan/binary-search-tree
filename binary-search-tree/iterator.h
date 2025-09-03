
#ifndef iterator_h
#define iterator_h

#include "treenode.h"

template <typename> class Position; // required forward declarations
template <typename> class BSTree;

// Inorder iterator (GTM, p. 434)

template <typename T>
class Iterator {

    friend class Position<T>;
    friend class BSTree<T>;

    public:
        Iterator();
        Iterator( const Position<T> & );
        const T &operator*(); // throws IllegalState and NoSuchObject
        Iterator<T> &operator++( int ); // throws IllegalState and NoSuchObject
        bool operator==( const Iterator & ) const; // throws IllegalState
        bool operator!=( const Iterator & ) const; // throws IllegalState

    private:
        TreeNode<T> *v;

}; // Iterator<T> class


template <typename T>
Iterator<T>::Iterator() // default constructor
{
    
    v = nullptr;
    
}



template <typename T>
Iterator<T>::Iterator(const Position<T> & positionObj) // overloaded constructor
{
    
    v = positionObj.node; // places iterator at a node that is not the super root
  
}



template <typename T>
const T & Iterator<T>::operator*() // overloaded * operator
{
    
    if (v == nullptr)
    {
        throw IllegalState("ERROR: node object in Position class is pointing to NULL");
    }
    
    else if (v->parent == nullptr)
    {
        throw NoSuchObject("ERROR: node object in Position class is pointing to the super root");
    }
    
    else
    {
        return v->object;     // returns the object of whatever the position node is pointing to (an object of type TreeNode)
    }
    
}



template <typename T>
Iterator<T> & Iterator<T>::operator++(int integer) // overloaded ++ operator
{
    
    if (v == nullptr)
    {
        throw IllegalState("ERROR: node object in Position class is pointing to NULL");
    }
    
    else if (v->parent == nullptr)
    {
        throw NoSuchObject("ERROR: node object in Position class is pointing to the super root");
    }
    
    else
    {
        TreeNode<T> *w = v->rightPtr;
        
        if (w != nullptr)
        {
            while (w != nullptr)
            {
                v = w;
                w = w->leftPtr;
                
            } // end while
             
        } // end if
        
        else
        {
            w = v->parent;
            
            while (v == w->rightPtr)
            {
                v = w;
                w = w->parent;
                
            } // end while
            
            v = w;
            
        } // end else
        
        return *this;

    }
        
}



template <typename T>
bool Iterator<T>::operator==(const Iterator & iteratorObj) const // overloaded equality operator
{
    if (v == nullptr)
    {
        throw IllegalState("ERROR: node object in == operator is pointing to null\n");
    }
    
    if (this->v == iteratorObj.v)
    {
        return true;
    }
    
    else
    {
        return false;
    }
    
}



template <typename T>
bool Iterator<T>::operator!=(const Iterator & iteratorObj) const // overloaded inequality operator
{
    
    if (v == nullptr)
    {
        throw IllegalState("ERROR: node object in != operator is pointing to null\n");
    }
    
    if (this->v != iteratorObj.v)
    {
        return true;
    }
    
    else
    {
        return false;
    }
    
}


#endif /* iterator_h */
