#include <iostream>
#include <memory>
#include <vector>
#include <cstring>

class FileSystemElement {
protected:
    std::string name;
    FileSystemElement(const std::string& name) : name(name) {}
    FileSystemElement* parent = nullptr;
public:
    enum class Type {FILE, FOLDER};
    virtual ~FileSystemElement() = default;
    virtual void displayInfo(int) const = 0;
    virtual size_t getSize() const = 0;
    virtual std::string getName() const = 0;
    virtual void setName(std::string) = 0;
    virtual void setParent(FileSystemElement*) = 0;
    virtual FileSystemElement* getParent() const = 0;
    /* ================================= */
    virtual Type getType() const = 0;
    virtual std::string getPath() const = 0;
};