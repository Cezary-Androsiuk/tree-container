#include "TreeContainer.h"

TreeContainer::TreeContainer() {}

template<typename DataType>
void TreeContainer<DataType>::setData(DataType *data)
{
    return
}

template<typename DataType>
DataType *TreeContainer<DataType>::dropData()
{

}

template<typename DataType>
void TreeContainer<DataType>::deleteData()
{
    if(!m_data)
        return;

#if TREE_CONTAINER_VERBOSE
    printf("deleting data")

#endif
    delete m_data;
}
