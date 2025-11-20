#include "FileSystemElement.h"

class File : public FileSystemElement {
private:
    size_t file_size;
public:
    File(const std::string& name, size_t size) : FileSystemElement(name), file_size(size) {}
    void displayInfo(int indent) const override {
        std::cout << std::string(indent, ' ') << "[File] " << name << " size: " << file_size << std::endl;
    }
    size_t getSize() const override { return file_size; }
    std::string getName() const override { return name; }
    void setName(std::string new_name) override { name = new_name; }
    FileSystemElement* getParent() const override { return parent; }
    void setParent(FileSystemElement* parent) override { this->parent = parent; }
    /* =============================================== */
    FileSystemElement::Type getType() const override { return Type::FILE; };
    std::string getPath() const override{
        return parent->getPath() + "/" + getName();
    }
};