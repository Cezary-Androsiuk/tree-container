#ifndef TREECONTAINER_H
#define TREECONTAINER_H

#include <cstdio>

#include "TreeConfig.h"

#include "TreeElement.h"

template<typename DataType>
class TreeContainer
{
public:
#if TREE_ELEMENTS_NAMING
    TreeContainer()
        : m_rootElement{"root", nullptr}
    {

    }
#else // TREE_ELEMENTS_NAMING
    TreeContainer()
        : m_rootElement{nullptr}
    {

    }
#endif // TREE_ELEMENTS_NAMING

    const TreeElement<DataType> &getRootElement()
    {
        return m_rootElement;
    }

private:
    TreeElement<DataType> m_rootElement;
};

#endif // TREECONTAINER_H
