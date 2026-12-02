#include <FrenchieCoreSerizliation.hpp>
#include <FrenchieCoreStringUtilities.hpp>

using namespace Frenchie::Core::Serizliation;

namespace Frenchie
{
    namespace Core
    {
        namespace Serizliation
        {
            // helpers
            class Helpers
            {
            public:

                static bool is_attachable(ElementRef* _Node, ElementRef* _Parent)
                {
                    if (_Node == nullptr || _Parent == nullptr || _Node == _Parent)
                        return false;

                    for (auto ancestor = _Parent; ancestor != nullptr; ancestor = ancestor->m_Parent)
                    {
                        if (ancestor == _Node)
                            return false;
                    }

                    return true;
                }

                // tree nodes
                static void detach_child(ElementRef* _This)
                {
                    if(_This == nullptr)
                        return;

                    // unlink child
                    if(_This->m_NextSibling != nullptr)
                        _This->m_NextSibling->m_PrevSibling = _This->m_PrevSibling;

                    if(_This->m_PrevSibling != nullptr)
                        _This->m_PrevSibling->m_NextSibling = _This->m_NextSibling;

                    // reset parent last child pointer
                    if(_This->m_Parent != nullptr && _This->m_Parent->m_LastChild == _This)
                    {
                        _This->m_Parent->m_LastChild =
                            _This->m_NextSibling != nullptr ?
                                _This->m_NextSibling :
                                    _This->m_PrevSibling;
                    }

                    // reset parent fist child pointer
                    if(_This->m_Parent != nullptr && _This->m_Parent->m_FirstChild == _This)
                    {
                        _This->m_Parent->m_FirstChild =
                            _This->m_PrevSibling != nullptr ?
                                _This->m_PrevSibling :
                                    _This->m_NextSibling;
                    }

                    // nullify pointers
                    _This->m_Parent      = nullptr;
                    _This->m_NextSibling = nullptr;
                    _This->m_PrevSibling = nullptr;
                }

                static bool attach_child_to_end(ElementRef* _Node, ElementRef* _Parent)
                {
                    if(_Node == nullptr || _Parent == nullptr || _Node->m_Document != _Parent->m_Document || !is_attachable(_Node, _Parent))
                        return false;

                    if(_Node->m_Parent != nullptr)
                        detach_child(_Node);
                    _Node->m_Parent = _Parent;

                    if(_Parent->m_FirstChild == nullptr)
                    {
                        _Parent->m_FirstChild = _Node;
                        if(_Parent->m_LastChild == nullptr)
                            _Parent->m_LastChild = _Node;
                        return true;
                    }

                    if(_Parent->m_LastChild == nullptr)
                    {
                        _Parent->m_LastChild = _Node;
                        if(_Parent->m_FirstChild == nullptr)
                            _Parent->m_FirstChild = _Node;
                        return true;
                    }

                    _Parent->m_LastChild->m_NextSibling = _Node;
                    _Node->m_PrevSibling = _Parent->m_LastChild;
                    _Parent->m_LastChild = _Parent->m_LastChild->m_NextSibling;
                    return true;
                }

                static bool attach_child_to_front(ElementRef* _Node, ElementRef* _Parent)
                {
                    if(_Node == nullptr || _Parent == nullptr || _Node->m_Document != _Parent->m_Document || !is_attachable(_Node, _Parent))
                        return false;

                    if(_Node->m_Parent != nullptr)
                        detach_child(_Node);
                    _Node->m_Parent = _Parent;

                    if(_Parent->m_FirstChild == nullptr)
                    {
                        _Parent->m_FirstChild = _Node;
                        if(_Parent->m_LastChild == nullptr)
                            _Parent->m_LastChild = _Node;
                        return true;
                    }

                    if(_Parent->m_LastChild == nullptr)
                    {
                        _Parent->m_LastChild = _Node;
                        if(_Parent->m_FirstChild == nullptr)
                            _Parent->m_FirstChild = _Node;
                        return true;
                    }

                    _Parent->m_FirstChild->m_PrevSibling = _Node;
                    _Node->m_NextSibling  = _Parent->m_FirstChild;
                    _Parent->m_FirstChild = _Parent->m_FirstChild->m_PrevSibling;
                    return true;
                }

                static bool attach_child_before(ElementRef* _Node, ElementRef* _Before)
                {
                    if(_Node == nullptr || _Before == nullptr || _Before->m_Parent == nullptr || _Node == _Before || _Node->m_Document != _Before->m_Document)
                        return false;

                    auto parent = _Before->m_Parent;
                    if(parent->m_FirstChild == nullptr || parent->m_LastChild == nullptr || !is_attachable(_Node, parent))
                        return false;

                    if(_Node->m_Parent != nullptr)
                        detach_child(_Node);
                    _Node->m_Parent = parent;

                    auto prevOfBefore = _Before->m_PrevSibling;

                    if(prevOfBefore != nullptr)
                        prevOfBefore->m_NextSibling = _Node;
                    _Node->m_PrevSibling = prevOfBefore;

                    _Before->m_PrevSibling = _Node;
                    _Node->m_NextSibling = _Before;

                    auto prev = parent->m_FirstChild->m_PrevSibling;

                    while (prev)
                    {
                        parent->m_FirstChild = prev;
                        prev = prev->m_PrevSibling;
                    }

                    return true;
                }

                static bool attach_child_after(ElementRef* _Node, ElementRef* _After)
                {
                    if(_Node == nullptr || _After == nullptr || _After->m_Parent == nullptr || _Node->m_Document != _After->m_Document || _Node == _After)
                        return false;

                    auto parent = _After->m_Parent;
                    if(parent->m_FirstChild == nullptr || parent->m_LastChild == nullptr || !is_attachable(_Node, parent))
                        return false;

                    if(_Node->m_Parent != nullptr)
                        detach_child(_Node);
                    _Node->m_Parent = parent;

                    auto nextOfAfter = _After->m_NextSibling;

                    if(nextOfAfter != nullptr)
                        nextOfAfter->m_PrevSibling = _Node;
                    _Node->m_NextSibling = nextOfAfter;

                    _After->m_NextSibling = _Node;
                    _Node->m_PrevSibling = _After;

                    auto next = parent->m_LastChild->m_NextSibling;

                    while (next)
                    {
                        parent->m_LastChild = next;
                        next = next->m_NextSibling;
                    }

                    return true;
                }
            };
        }
    }
}

ElementRef::ElementRef(const Document* _Document) : m_Document(_Document){}
ElementRef::~ElementRef(){}

// ElementObj
ElementObj::ElementObj(ElementRef* _Ref) : m_Ref(_Ref){}
ElementObj::~ElementObj(){}

int ElementObj::get_attributes() const
{
    return m_Ref != nullptr ? m_Ref->m_Attributes : -1;
}

ElementRef* ElementObj::get_ref() const
{
    return m_Ref;
}

const Document* ElementObj::get_document() const
{
    return m_Ref != nullptr ? m_Ref->m_Document : nullptr;
}

std::string_view ElementObj::get_name() const
{
    return m_Ref != nullptr ? m_Ref->m_Name : std::string_view();
}

std::string_view ElementObj::get_value() const
{
    return m_Ref != nullptr ? m_Ref->m_Value : std::string_view();
} 

ElementObj ElementObj::get_next() const
{
    return m_Ref != nullptr ? ElementObj(m_Ref->m_NextSibling) : ElementObj();
}

ElementObj ElementObj::get_prev() const
{
    return m_Ref != nullptr ? ElementObj(m_Ref->m_PrevSibling) : ElementObj();
}

ElementObj ElementObj::get_first() const
{
    return m_Ref != nullptr ? ElementObj(m_Ref->m_FirstChild) : ElementObj();
}

ElementObj ElementObj::get_last() const
{
    return m_Ref != nullptr ? ElementObj(m_Ref->m_LastChild) : ElementObj();
}

ElementObj ElementObj::get_parent() const
{
    return m_Ref != nullptr ? ElementObj(m_Ref->m_Parent) : ElementObj();
}

void ElementObj::set_name(const std::string& _Value)
{
    if(m_Ref != nullptr)
        m_Ref->m_Name = m_Ref->m_Document->copy_string(_Value);
}

void ElementObj::set_value(const std::string& _Value)
{
    if(m_Ref != nullptr)
        m_Ref->m_Value = m_Ref->m_Document->copy_string(_Value);
}

void ElementObj::set_attributes(const int& _Attributes)
{
    if(m_Ref != nullptr)
        m_Ref->m_Attributes = _Attributes;
}

const ElementItr ElementObj::begin() const
{
    return ElementItr(get_first());
}

const ElementItr ElementObj::end() const
{
    return ElementItr(ElementObj(nullptr));
}

size_t ElementObj::size() const
{
    size_t size = 0;
    for(const auto& child : *this)
        ++size;
    return size;
}

bool ElementObj::empty() const
{
    return begin() == end();
}

bool ElementObj::is_null() const
{
    return m_Ref == nullptr || m_Ref->m_Document == nullptr;
}

bool ElementObj::is_not_null() const
{
    return m_Ref != nullptr && m_Ref->m_Document != nullptr;
}

ElementObj ElementObj::append_node(const std::string& _Name, const std::string& _Value, const int& _Attributes)
{
    if(m_Ref == nullptr || m_Ref->m_Document == nullptr)
        return ElementObj();

    ElementObj obj = m_Ref->m_Document->create_node();
    obj.set_name(_Name);
    obj.set_value(_Value);
    obj.set_attributes(_Attributes);

    if(m_Ref->m_Document->append_node(obj, *this))
        return obj;

    obj.remove();
    return ElementObj();
}

ElementObj ElementObj::append_node_after(const std::string& _Name, const std::string& _Value, const int& _Attributes)
{
    if(m_Ref == nullptr || m_Ref->m_Document == nullptr)
        return ElementObj();

    ElementObj obj = m_Ref->m_Document->create_node();
    obj.set_name(_Name);
    obj.set_value(_Value);
    obj.set_attributes(_Attributes);

    if(m_Ref->m_Document->append_node_after(obj, *this))
        return obj;

    obj.remove();
    return ElementObj();
}

ElementObj ElementObj::prepend_node(const std::string& _Name, const std::string& _Value, const int& _Attributes)
{
    if(m_Ref == nullptr || m_Ref->m_Document == nullptr)
        return ElementObj();

    ElementObj obj = m_Ref->m_Document->create_node();
    obj.set_name(_Name);
    obj.set_value(_Value);
    obj.set_attributes(_Attributes);
    
    if(m_Ref->m_Document->prepend_node(obj, *this))
        return obj;

    obj.remove();
    return ElementObj();
}

ElementObj ElementObj::prepend_node_before(const std::string& _Name, const std::string& _Value, const int& _Attributes)
{
    if(m_Ref == nullptr || m_Ref->m_Document == nullptr)
        return ElementObj();

    ElementObj obj = m_Ref->m_Document->create_node();
    obj.set_name(_Name);
    obj.set_value(_Value);
    obj.set_attributes(_Attributes);

    if(m_Ref->m_Document->prepend_node_before(obj, *this))
        return obj;

    obj.remove();
    return ElementObj();
}

void ElementObj::remove()
{
    Helpers::detach_child(m_Ref);
}

bool ElementObj::operator ==(const ElementObj& _Other) const
{
    return m_Ref == _Other.m_Ref;
}

bool ElementObj::operator !=(const ElementObj& _Other) const
{
    return m_Ref != _Other.m_Ref;
}

// ElementItr
ElementItr::ElementItr(const ElementObj& _Object) : m_Object(_Object){}
ElementItr::~ElementItr(){}

ElementObj  ElementItr::operator*() const
{
    return m_Object;
}

ElementObj* ElementItr::operator->()
{
    return &m_Object;
}

ElementItr& ElementItr::operator++()
{
    m_Object = m_Object.get_next();
    return *this;
}

ElementItr& ElementItr::operator--()
{
    m_Object = m_Object.get_prev();
    return *this;
}

ElementItr  ElementItr::operator++(int)
{
    ElementItr previous = *this;
    ++(*this);
    return previous;
}

ElementItr  ElementItr::operator--(int)
{
    ElementItr previous = *this;
    --(*this);
    return previous;
}

bool ElementItr::operator ==(const ElementItr& _Other) const
{
    return m_Object == _Other.m_Object;
}

bool ElementItr::operator !=(const ElementItr& _Other) const
{
    return m_Object != _Other.m_Object;
}

// Document
Document::Document(){}

ElementObj Document::get_root() const
{
    if(m_DocumentObj.is_null())
        m_DocumentObj = create_node();
    return m_DocumentObj;
}

void Document::release()
{
    // release memory pools
    m_ElementsMemoryPool.release();
    m_StringMemoryPool.release();

    // nullify root
    m_DocumentObj = ElementObj(nullptr);
}

ElementObj Document::create_node(std::string_view _Name, std::string_view _Value, const int& _Attributes) const
{
    // allocate and construct element
    ElementRef* newElement = m_ElementsAllocator.allocate(1);
    m_ElementsAllocator.construct<ElementRef>(newElement, this);

    // creat object
    newElement->m_Name        = _Name;
    newElement->m_Value       = _Value;
    newElement->m_Attributes  = _Attributes;

    return ElementObj(newElement);
}

bool Document::append_node(const ElementObj& _Node, const ElementObj& _Parent) const
{
    return Helpers::attach_child_to_end(_Node.m_Ref, _Parent.m_Ref);
}

bool Document::append_node_after(const ElementObj& _Node, const ElementObj& _Parent) const
{
    return Helpers::attach_child_after(_Node.m_Ref, _Parent.m_Ref);
}

bool Document::prepend_node(const ElementObj& _Node, const ElementObj& _Parent) const
{
    return Helpers::attach_child_to_front(_Node.m_Ref, _Parent.m_Ref);
}

bool Document::prepend_node_before(const ElementObj& _Node, const ElementObj& _Parent) const
{
    return Helpers::attach_child_before(_Node.m_Ref, _Parent.m_Ref);
}

std::string_view Document::copy_string(const std::string_view& _Value) const
{
    if(_Value.empty())
        return std::string_view();

    char* value = m_StringAllocator.allocate(_Value.size() + 1);
    std::memcpy(value, _Value.data(), _Value.size());
    value[_Value.size()] = '\0';

    return std::string_view(value, _Value.size());
}