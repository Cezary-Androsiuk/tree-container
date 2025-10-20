#ifndef TREECONTAINER_H
#define TREECONTAINER_H

#include <cstdio>

#include "TreeConfig.h"
#include "TreeElement.h"

template<typename DataType>
class TreeContainer
{
public:
    TreeContainer()
        : m_rootElement{new TreeElement<DataType>(nullptr)}
    {

    }

    TreeElement<DataType> *getRootElement()
    {
        return m_rootElement;
    }

private:
    TreeElement<DataType> *m_rootElement;
};

#endif // TREECONTAINER_H
