#ifndef AVLTREE_H
#define AVLTREE_H
#include "binarySearchTree.h"
#include "linkedStack.h"
#include <sstream>
#include <iostream>

template <class t>
class AVLTree : public binarySearchTree<t>
{
public:
    void insert(const t &insertItem);
    AVLTree(int (*comp)(const t &, const t &));
    void deleteNode(const t &deleteItem);
    class Iterator
    {
    public:
        Iterator(binaryNode<t> *currentNode);
        bool hasNext();
        t next();
        Iterator operator++();
        t &operator*();

    private:
        linkedStack<binaryNode<t> *> nodeStack;
        void pushLeftNodes(binaryNode<t> *node);
    };
    Iterator begin() { return Iterator(this->getRoot()); };
    Iterator find(const t &searchItem) const;
    Iterator end() { return Iterator(nullptr); };
    bool isBalanced();

private:
    void balanceFromLeft(binaryNode<t> *&currentNode);
    void balanceFromRight(binaryNode<t> *&currentNode);
    void rotateToLeft(binaryNode<t> *&currentNode);
    void rotateToRight(binaryNode<t> *&currentNode);
    void insertIntoAVL(binaryNode<t> *&currentNode, binaryNode<t> *newNode, bool &isTaller);
    Iterator find(const t &searchItem, binaryNode<t> *currentItem) const;
    int calculateBalanceAtRoot();
    int calculateBalance(binaryNode<t> *currentNode);
    bool isBalanced(binaryNode<t> *currentNode);
    void balanceTree(binaryNode<t> *&u);
    void deleteFromTree(binaryNode<t> *&u, const t &key);

    binaryNode<t> *findMin(binaryNode<t> *node) const;
};

template <class t>
AVLTree<t>::AVLTree(int (*comp)(const t &, const t &)) : binarySearchTree<t>(comp) {}

template <class t>
void AVLTree<t>::insert(const t &insertItem)
{
    bool isTaller = false;
    binaryNode<t> *newNode = new binaryNode<t>;
    newNode->data = new t(insertItem);
    newNode->bfactor = 0;
    newNode->lLink = nullptr;
    newNode->rLink = nullptr;
    insertIntoAVL(this->getRoot(), newNode, isTaller);
}

template <class t>
void AVLTree<t>::insertIntoAVL(binaryNode<t> *&currentNode, binaryNode<t> *newNode, bool &isTaller)
{
    if (currentNode == nullptr)
    {
        currentNode = newNode;
        isTaller = true;
    }
    else
    {
        int cmp = this->compare(**newNode, **currentNode);
        if (cmp == 0)
        {
            throw std::invalid_argument("No duplicates allowed");
        }
        else if (cmp == -1)
        {
            insertIntoAVL(currentNode->lLink, newNode, isTaller);
            if (isTaller)
            {
                switch (currentNode->bfactor)
                {
                case -1:
                    balanceFromLeft(currentNode);
                    isTaller = false;
                    break;
                case 0:
                    currentNode->bfactor = -1;
                    isTaller = true;
                    break;
                case 1:
                    currentNode->bfactor = 0;
                    isTaller = false;
                }
            }
        }
        else
        {
            insertIntoAVL(currentNode->rLink, newNode, isTaller);
            if (isTaller)
            {
                switch (currentNode->bfactor)
                {
                case -1:
                    currentNode->bfactor = 0;
                    isTaller = false;
                    break;
                case 0:
                    currentNode->bfactor = 1;
                    isTaller = true;
                    break;
                case 1:
                    balanceFromRight(currentNode);
                    isTaller = false;
                }
            }
        }
    }
}

template <class t>
void AVLTree<t>::balanceFromLeft(binaryNode<t> *&currentNode)
{
    binaryNode<t> *lChild;
    binaryNode<t> *lChild_RChild;
    lChild = currentNode->lLink;

    switch (lChild->bfactor)
    {
    case 0:
    case -1: // left subtree of the current node is left high
        currentNode->bfactor = 0;
        lChild->bfactor = 0;
        rotateToRight(currentNode);
        break;
    // left subtree of current node is balanced is an error
       // throw std::runtime_error("Left subtree is balanced.");
    case 1: // left subtree of the current node is right high (current node is left high)
        lChild_RChild = lChild->rLink;
        switch (lChild_RChild->bfactor)
        {
        case -1:
            currentNode->bfactor = 1;
            lChild->bfactor = 0;
            break;
        case 0:
            currentNode->bfactor = 0;
            lChild->bfactor = 0;
            break;
        case 1:
            currentNode->bfactor = 0;
            lChild->bfactor = -1;
            break;
        }
        lChild_RChild->bfactor = 0;
        rotateToLeft(currentNode->lLink);
        rotateToRight(currentNode);
        break;
    }
}

template <class t>
void AVLTree<t>::balanceFromRight(binaryNode<t> *&currentNode)
{
    binaryNode<t> *rChild = currentNode->rLink;
    switch (rChild->bfactor)
    {
    case -1:
        switch (rChild->lLink->bfactor)
        {
        case -1:
            currentNode->bfactor = 0;
            rChild->bfactor = 1;
            break;
        case 0:
            currentNode->bfactor = 0;
            rChild->bfactor = 0;
            break;
        case 1:
            currentNode->bfactor = -1;
            rChild->bfactor = 0;
        }
        rChild->lLink->bfactor = 0;
        rotateToRight(currentNode->rLink);
        rotateToLeft(currentNode);
        break;
    case 0:
        //throw std::runtime_error("Right Subtree is balanced.");
    case 1:
        currentNode->bfactor = 0;
        rChild->bfactor = 0;
        rotateToLeft(currentNode);
        break;
    }
}

template <class t>
void AVLTree<t>::rotateToLeft(binaryNode<t> *&currentNode)
{
    binaryNode<t> *newRootNode;
    if (currentNode == nullptr || currentNode->rLink == nullptr)
    {
        throw std::out_of_range("Cannot rotate empty node.");
    }
    newRootNode = currentNode->rLink;
    currentNode->rLink = newRootNode->lLink;
    newRootNode->lLink = currentNode;
    currentNode = newRootNode;
}

template <class t>
void AVLTree<t>::rotateToRight(binaryNode<t> *&currentNode)
{
    binaryNode<t> *newRootNode;
    if (currentNode == nullptr || currentNode->lLink == nullptr)
    {
        throw std::out_of_range("Cannot rotate empty node.");
    }
    newRootNode = currentNode->lLink;
    currentNode->lLink = newRootNode->rLink;
    newRootNode->rLink = currentNode;
    currentNode = newRootNode;
}

template <class t>
inline void AVLTree<t>::deleteNode(const t &deleteItem)
{
    try
    {
        deleteFromTree(this->root, deleteItem);
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }
}

template <class t>
typename AVLTree<t>::Iterator AVLTree<t>::find(const t &searchItem) const
{
    Iterator it = find(searchItem, this->root);
    while (it.hasNext() && *it != searchItem)
    {
        ++it;
    }
    return it;
}
template <class t>
bool AVLTree<t>::isBalanced()
{
    calculateBalanceAtRoot();
    return isBalanced(this->getRoot());
}
template <class t>
typename AVLTree<t>::Iterator AVLTree<t>::find(const t &searchItem, binaryNode<t> *currentItem) const
{
    if (currentItem == nullptr)
    {
        return AVLTree<t>::Iterator(nullptr);
    }
    int cmp = this->compare(searchItem, **currentItem);
    if (cmp == 0)
    {
        return AVLTree<t>::Iterator(currentItem);
    }
    else if (cmp == 1)
    {
        return find(searchItem, currentItem->rLink);
    }
    else
    {
        return find(searchItem, currentItem->lLink);
    }
}

template <class t>
int AVLTree<t>::calculateBalanceAtRoot()
{
    return calculateBalance(this->getRoot());
}

template <class t>
int AVLTree<t>::calculateBalance(binaryNode<t> *currentNode)
{
    if (currentNode != nullptr)
    {

        calculateBalance(currentNode->lLink);
        calculateBalance(currentNode->rLink);
        currentNode->bfactor = this->height(currentNode->rLink) - this->height(currentNode->lLink);
        return currentNode->bfactor;
    }
    return 0;
}

template <class t>
bool AVLTree<t>::isBalanced(binaryNode<t> *currentNode)
{
    if (currentNode == nullptr)
        return true;

    bool balance = !(currentNode->bfactor > 1 || currentNode->bfactor < -1);
    return balance && isBalanced(currentNode->lLink) && isBalanced(currentNode->rLink);
}

template <class t>
void AVLTree<t>::balanceTree(binaryNode<t> *&u)
{
    int balance = this->height(u->rLink) -this->height(u->lLink);
    if (balance > 1)
    {
        balanceFromRight(u);
    }
    else if (balance < -1)
    {
        balanceFromLeft(u);
    }
}

template <class t>
inline void AVLTree<t>::deleteFromTree(binaryNode<t> *&u, const t &key)
{
    binaryNode<t> *temp;
    binaryNode<t> *replace;

    if (u == nullptr)
    {
        return;
    }
    int compareValue = this->compare(key, *u->data);
    if (compareValue == -1)
    {
        deleteFromTree(u->lLink, key);
    }
    else if (compareValue == 1)
    {
        deleteFromTree(u->rLink, key);
    }
    else
    {
        temp = u;
        if (u->lLink == nullptr && u->rLink == nullptr)
        {
            u = nullptr;
        }
        else if (u->lLink == nullptr)
        {
            u = u->rLink;
            delete temp;
        }
        else if (u->rLink == nullptr)
        {
            u = u->lLink;
            delete temp;
        }
        else
        {
            temp = findMin(u->rLink);
            u->data = temp->data;
            deleteFromTree(u->rLink, *temp->data);
        }
    }
    if (u == nullptr)
    {
        return;
    }
   
    balanceTree(u);
    calculateBalance(u);
}

template <class t>
inline binaryNode<t> *AVLTree<t>::findMin(binaryNode<t> *node) const
{
    binaryNode<t> *current = node;
    while (current && current->lLink != nullptr)
    {
        current = current->lLink;
    }
    return current;
}

template <class t>
AVLTree<t>::Iterator::Iterator(binaryNode<t> *currentNode)
{
    pushLeftNodes(currentNode);
}
template <class t>
bool AVLTree<t>::Iterator::hasNext()
{
    return !nodeStack.isEmptyStack();
}
template <class t>
t AVLTree<t>::Iterator::next()
{
    if (nodeStack.isEmptyStack())
    {
        throw std::out_of_range("No more elements");
    }
    binaryNode<t> *node = nodeStack.top();
    nodeStack.pop();
    t data = **node;
    if (node->rLink != nullptr)
    {
        pushLeftNodes(node->rLink);
    }
    return data;
}
template <class t>
typename AVLTree<t>::Iterator AVLTree<t>::Iterator::operator++()
{
    if (nodeStack.isEmptyStack())
    {
        throw std::out_of_range("No more elements");
    }
    binaryNode<t> *node = nodeStack.top();
    nodeStack.pop();
    if (node->rLink != nullptr)
    {
        pushLeftNodes(node->rLink);
    }
    return *this;
}
template <class t>
t &AVLTree<t>::Iterator::operator*()
{
    if (nodeStack.isEmptyStack())
    {
        throw std::out_of_range("No more elements");
    }
    binaryNode<t> *node = nodeStack.top();
    return **node;
}
template <class t>
void AVLTree<t>::Iterator::pushLeftNodes(binaryNode<t> *node)
{
    while (node != nullptr)
    {
        nodeStack.push(node);
        node = node->lLink;
    }
}

#endif