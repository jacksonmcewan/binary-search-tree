//
//  test.h
//  P2 CODE
//
//  Created by Jackson McEwan on 10/4/21.
//

#ifndef test_h
#define test_h

template <typename T>
void BSTree<T>::removeNodeWithTwoChildren( TreeNode<T> * toRemove)
{
    TreeNode<T> *smallestNode = getMinNode(toRemove->rightPtr);
        
    if (toRemove == toRemove->parent->leftPtr) // toRemove is parent's left child
    {
        
        if (toRemove->parent = root) // toRemove is the root
        {
            
            if (smallestNode->parent == toRemove)
            {
                smallestNode->parent = root;
                
                toRemove->leftPtr->parent = smallestNode;
                smallestNode->leftPtr = toRemove->leftPtr;
                
                delete toRemove;
            }
            
            smallestNode->parent->leftPtr = nullptr;

            root->leftPtr = smallestNode;
            smallestNode->parent = root;
            
            smallestNode->leftPtr = toRemove->leftPtr;
            smallestNode->rightPtr = toRemove->rightPtr;
            
            toRemove->leftPtr->parent = smallestNode;
            toRemove->rightPtr->parent = smallestNode;
            
            delete toRemove;
            
        }
        
        else if (smallestNode->parent == toRemove) // toRemove is last full node
        {
            toRemove->rightPtr == nullptr;
            
            toRemove->parent->leftPtr = smallestNode;
            smallestNode->parent = toRemove->parent;
            
            toRemove->leftPtr->parent = smallestNode;
            smallestNode->leftPtr = toRemove->leftPtr;
            
            delete toRemove;
        }
        
        else // otherwise
        {
            
            smallestNode->parent->leftPtr = nullptr;
            
            toRemove->parent->leftPtr = smallestNode;
            
            toRemove->rightPtr->parent = smallestNode;
            toRemove->leftPtr->parent = smallestNode;
            
            delete toRemove;
            
        }
    }
        
    
    else if (toRemove == toRemove->parent->rightPtr) // toRemove is on right
    {
        if (smallestNode->parent == toRemove) // toRemove is last full node
        {
            toRemove->rightPtr == nullptr;
            
            toRemove->parent->rightPtr = smallestNode;
            smallestNode->parent = toRemove->parent;
            
            toRemove->leftPtr->parent = smallestNode;
            smallestNode->leftPtr = toRemove->leftPtr;
            
            delete toRemove;
        }
        
        else // otherwise
        {
            smallestNode->parent->leftPtr = nullptr;
            
            toRemove->parent->rightPtr = smallestNode;
            
            toRemove->rightPtr->parent = smallestNode;
            toRemove->leftPtr->parent = smallestNode;
            
            delete toRemove;
        }
    }
    // toRemove is on the right
        // toRemove is the last node before smallest
        // otherwise
}


#endif /* test_h */
