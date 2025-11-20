#include "FileSystemElement.h"
#include <algorithm>

class Folder : public FileSystemElement {
private:
   
    std::vector<std::unique_ptr<FileSystemElement>>::iterator
        searchLocalIter(std::string name) {
        auto it = find_if(elements.begin(), elements.end(),
            [&name](const auto& elem) { return elem->getName() == name; });
        return it;
    }

public:
    std::vector<std::unique_ptr<FileSystemElement>> elements;
    Folder(const std::string& name) : FileSystemElement(name) {}
    std::string getName() const override { return name; }
    void setName(std::string new_name) override { name = new_name; }
    FileSystemElement* getParent() const override { return parent; }
    void setParent(FileSystemElement* parent) override { this->parent = parent; }
    FileSystemElement::Type getType() const override { return Type::FOLDER; };
    size_t getSize() const override {
        size_t total_size = 0;
        for (const auto& elem : elements)
            total_size += elem->getSize();
        return total_size;
    }

    Folder* createFolder(std::string name) {
        auto new_folder = std::make_unique<Folder>(name);
        Folder* raw_ptr = new_folder.get();
        raw_ptr->setParent(this);
        elements.push_back(std::move(new_folder));
        return raw_ptr;
    }

    File* createFile(std::string name, size_t size) {
        auto new_file = std::make_unique<File>(name, size);
        File* raw_ptr = new_file.get();
        raw_ptr->setParent(this);
        std::cout << this << '\n';
        std::cout << raw_ptr->getParent() << '\n';
        elements.push_back(std::move(new_file));
        return raw_ptr;
    }

    void displayInfo(int indent = 0) const override { // indent - îòñòóï
        std::cout << std::string(indent, ' ') << "[Folder] " << name << std::endl;
        for (const auto& elem : elements)
            elem->displayInfo(indent + 3);
    }

    FileSystemElement* searchLocal(const std::string& name) {
        auto it = searchLocalIter(name); // elements.end();
        if (it != elements.end()) return it->get();
        else return nullptr;
    }

    bool removeElement(const std::string& name) {
        auto it = searchLocalIter(name);
        if (it != elements.end()) {
            elements.erase(it);
            return true;
        }
        return false;
    }

    FileSystemElement* deepSearch(const std::string& name) {
        for (auto& element : elements) { // element - unique_ptr<FileSystemElement>
            switch (element->getType()) {
            case Type::FILE:
                if (name == element->getName()) { return element.get(); }
                break;
            case Type::FOLDER:
                if (name == element->getName()) { return element.get(); }
                auto ptr = static_cast<Folder*>(element.get())->deepSearch(name);
                if(ptr) return ptr;
                break;
            }
        }
        return nullptr;
    }
    
    void calculateElements(int& fileCount, int& folderCount) {
        for (auto& element : elements) {
            switch (element->getType()) {
            case Type::FILE:
                fileCount++; break;
            case Type::FOLDER:
                folderCount++;
                static_cast<Folder*>(element.get())->calculateElements(fileCount, folderCount);
                break;
            }
        }
    }

    std::string getPath() const override {
        if(parent) return parent->getPath() + "/" + getName();
        return "/" + getName();
    }

}; /* Êîíåö êëàññà Folder */