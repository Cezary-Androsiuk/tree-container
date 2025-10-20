#ifndef TREECONTAINER_H
#define TREECONTAINER_H

#include <cstdio>

#define TREE_CONTAINER_VERBOSE true

template<typename DataType>
class TreeContainer
{
public:
    TreeContainer();

    void setData(DataType *data);
    DataType *dropData();
    void deleteData();

private:
    DataType *m_data;
};

#endif // TREECONTAINER_H
