
#ifndef position_h
#define position_h

#include "errors.h"

template <typename T> class BSTree;   // required forward declarations
template <typename T> class Iterator;

template <typename T>
class Position {

  friend class BSTree<T>;
  friend class Iterator<T>;

  public:
    Position();
    const T &operator*() const; // throws NoSuchObject and IllegalState

  private:
    TreeNode<T> *node;

}; // Position<T> class


template <typename T>
Position<T>::Position() // default constructor
{
    
    node = nullptr;
    
}



template <typename T>
const T& Position<T>::operator*() const // overloaded * operator
{
    
    if (node == nullptr)
    {
        
        throw IllegalState("ERROR: node object in Position class is pointing to NULL");
        
    }
    
    else if (node->parent == nullptr)
    {
        
        throw NoSuchObject("ERROR: node object in Position class is pointing to the super root");
        
    }
    
    else
    {
        return node->object; // returns the object of whatever the position node is pointing to (an object in TreeNode)
    }

}


#endif /* position_h */
