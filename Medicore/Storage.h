#pragma once
#pragma once

// ============================================================
// Generic template storage class — replaces std::vector
// Stores up to 100 items of any type
// ============================================================
template <typename T>
class Storage
{
private:
    T* data[100];
    int count;

public:
    // Constructor
    Storage()
    {
        count = 0;
        for (int i = 0; i < 100; i++)
            data[i] = nullptr;
    }

    // Destructor — free all allocated memory
    ~Storage()
    {
        for (int i = 0; i < count; i++)
        {
            delete data[i];
            data[i] = nullptr;
        }
    }

    // Add a new item (takes ownership of pointer)
    bool add(T* item)
    {
        if (count >= 100)
            return false;
        data[count++] = item;
        return true;
    }

    // Remove item by index
    void removeAt(int index)
    {
        if (index < 0 || index >= count)
            return;
        delete data[index];
        for (int i = index; i < count - 1; i++)
            data[i] = data[i + 1];
        data[count - 1] = nullptr;
        count--;
    }

    // Find by ID — returns pointer or nullptr
    T* findById(int id) const
    {
        for (int i = 0; i < count; i++)
            if (data[i]->getId() == id)
                return data[i];
        return nullptr;
    }

    // Get item at index
    T* get(int index) const
    {
        if (index < 0 || index >= count)
            return nullptr;
        return data[index];
    }

    // Get current count
    int size() const { return count; }

    // Remove by ID — returns true if found and removed
    bool removeById(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (data[i]->getId() == id)
            {
                removeAt(i);
                return true;
            }
        }
        return false;
    }

    // Clear all items without deleting (used when objects
    // are managed elsewhere)
    void clear()
    {
        for (int i = 0; i < count; i++)
            data[i] = nullptr;
        count = 0;
    }
};