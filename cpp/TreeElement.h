#ifndef TREEELEMENT_H
#define TREEELEMENT_H

#include <cstdio>
#include <string>
#include <vector>

#include "TreeConfig.h"
#include "TreeExceptions.h"

template<typename DataType>
class TreeContainer;

template<typename DataType>
class TreeElement
{
    friend class TreeContainer<DataType>;

#if TREE_ELEMENTS_NAMING
    TreeElement(const std::string &elementName, TreeElement<DataType> *parent) noexcept
        : m_elementName{elementName}
        , m_parentElement{parent}
        , m_data{nullptr}
    {
        printf("Created TreeElement\n");
    }
#else // TREE_ELEMENTS_NAMING
    TreeElement(TreeElement<DataType> *parent) noexcept
        : m_parentElement{parent}
        , m_data{nullptr}
    {
        printf("Created TreeElement\n");
    }
#endif // TREE_ELEMENTS_NAMING

public:

    TreeElement(const TreeElement<DataType>&) = delete;
    TreeElement<DataType>& operator=(const TreeElement<DataType>&) = delete;

    ~TreeElement() noexcept
    {
        this->deleteChildrenElements();
        if(m_data)
        {
            delete m_data;
        }
    }

    TreeElement<DataType> &toRef() noexcept{
        return *this;
    }

    const TreeElement<DataType> &toConstRef() const noexcept{
        return *this;
    }

    std::string toJsonString(std::string (DataType::*methodDataToJsonString)() const) const noexcept
    {
        std::string string("{");

        std::string dataAsString(R"("")");
        if(m_data)
        {
            const DataType &data = *m_data;
            /// assert that given method returns valid object
            dataAsString = (data.*methodDataToJsonString)();

            /// this can be valid
            if(dataAsString.empty())
                dataAsString = R"("")";

            /// assert that in dataAsString:
            /// has "" or {} or [] at start and end,
            /// doesn't have any special characters

            /// if not then exception
            /// throw InvalidDataJsonFormatingTreeException(dataAsString);
        }

#if TREE_ELEMENTS_NAMING
        /// assert that name doesn't have any special characters
        /// if not
        /// throw InvalidNameJsonFormatingTreeException(m_elementName);

        string += R"("name": ")" + m_elementName +
                  R"(", "data": )" + dataAsString +
                  R"(, "children": [)";
#else // TREE_ELEMENTS_NAMING
        string += R"("data": )" + dataAsString +
                  R"(, "children": [)";
#endif // TREE_ELEMENTS_NAMING
        auto count = m_childrenElements.size();
        for(int i=0; i<count; i++)
        {
            string += m_childrenElements[i]->toJsonString(methodDataToJsonString);
            if(count-1 > i)
                string += ", ";
        }

        return string + "]}";
    }

#if TREE_ELEMENTS_NAMING
    const std::string &getElementName() noexcept
    {
        return m_elementName;
    }
#else // TREE_ELEMENTS_NAMING

#endif // TREE_ELEMENTS_NAMING

    TreeElement<DataType> &getParent() const
    {
        if(m_parentElement)
            return *m_parentElement;
        else
            throw NoRootParentTreeException();
    }
    DataType &getData() const
    {
        if(m_data)
            return *m_data;
        else
            throw NoDataTreeException();
    }
    const std::vector<TreeElement<DataType> *const> &getChildrenElementss() const
    {
        return m_childrenElements;
    }

    int getChildrenElementsCount() const noexcept
    {
        return m_childrenElements.size();
    }

    TreeElement<DataType> &getChildElement(int position)
    {
        if(position >= m_childrenElements.size())
            throw NotExistingChildTreeException(position, m_childrenElements.size());

        return m_childrenElements[position];
    }

    const TreeElement<DataType> &getConstChildElement(int position) const
    {
        if(position >= m_childrenElements.size())
            throw NotExistingChildTreeException(position, m_childrenElements.size());

        return m_childrenElements[position];
    }

#if TREE_ELEMENTS_NAMING
    void setElementName(const std::string &elementName) noexcept
    {
        m_elementName = elementName;
    }
#else // TREE_ELEMENTS_NAMING

#endif // TREE_ELEMENTS_NAMING

    void reserveChildrenElementsMemory(int expectedChildrenElementsCount)
    {
        m_childrenElements.reserve(expectedChildrenElementsCount);
    }

#if TREE_ELEMENTS_NAMING
    TreeElement<DataType> &createChildElement(const std::string &elementName, DataType *data)
    {
        TreeElement<DataType> *childElement = new TreeElement<DataType>(elementName, this);
        childElement->setData(data);

        m_childrenElements.push_back(childElement);
        return *childElement;
    }
#else
    TreeElement<DataType> &createChildElement(DataType *data)
    {
        TreeElement<DataType> *childElement = new TreeElement<DataType>(this);
        childElement->setData(data);

        m_childrenElements.push_back(childElement);
        return *childElement;
    }
#endif

    void deleteChildElement(int position)
    {
        if(m_childrenElements.size() >= position)
            throw NotExistingChildTreeException(position, m_childrenElements.size());

        delete m_childrenElements[position];
        m_childrenElements.erase(m_childrenElements.begin() + position);
    }

    void deleteChildrenElements() noexcept
    {
        for(int i=0; i<m_childrenElements.size(); i++)
        {
            delete m_childrenElements[i];
        }
        m_childrenElements.clear();
    }


    /// sets data pointer, old data will be deleted
    /// this class is now the ower of the data - deletes it after destruction
    void setData(DataType *data) noexcept
    {
        if(m_data){
#if TREE_CONTAINER_VERBOSE
            printf("replacing data from (%p) to (%p)\n", m_data, data);
            fflush(stdout);
#endif
            this->deleteData();
        }

        m_data = data;
    }

    /// returns pointer to the data and sets pointer to null
    DataType *dropData() noexcept
    {
        DataType *tmp = m_data;
        m_data = nullptr;
        return tmp;
    }

    /// delete data from existance
    void deleteData() noexcept
    {
        if(!m_data){
#if TREE_CONTAINER_VERBOSE
            printf("unable to delete null data\n");
#endif
            return;
        }

#if TREE_CONTAINER_VERBOSE
        printf("deleting data (%p)...\n", m_data);
        fflush(stdout);
#endif
        delete m_data;
        m_data = nullptr;
    }

private:
#if TREE_ELEMENTS_NAMING
    std::string m_elementName;
#endif // TREE_ELEMENTS_NAMING

    TreeElement<DataType> *const m_parentElement;

    std::vector<TreeElement<DataType> * const> m_childrenElements;

    DataType *m_data;
};

#endif // TREEELEMENT_H
