#include "Folder.h"

std::unique_ptr<Folder> createTestFileSystem();

int main() {
    auto root = createTestFileSystem(); // êîðíåâàÿ ïàïêà
    root->displayInfo();                // âûâîä èåðàðõèè
    std::cout << root->deepSearch("README.md")->getPath() << '\n';

    return 0;
}

std::unique_ptr<Folder> createTestFileSystem() {
    auto root = std::make_unique<Folder>("root");

    // Ñîçäàåì ïàïêè ïåðâîãî óðîâíÿ
    Folder* documents = root->createFolder("documents");
    Folder* images = root->createFolder("images");

    // Çàïîëíÿåì ïàïêó documents
    documents->createFile("resume.pdf", 2048);
    documents->createFile("contract.docx", 4096);

    Folder* projects = documents->createFolder("projects");
    projects->createFile("main.cpp", 1536);
    projects->createFile("utils.h", 512);
    projects->createFile("README.md", 1024);

    Folder* work = documents->createFolder("work");
    work->createFile("report.xlsx", 3072);
    work->createFile("presentation.pptx", 6144);

    // Çàïîëíÿåì ïàïêó images
    images->createFile("photo.jpg", 10240);
    images->createFile("screenshot.png", 8192);

    Folder* vacations = images->createFolder("vacations");
    vacations->createFile("beach.jpg", 15360);
    vacations->createFile("mountain.png", 12288);

    Folder* screenshots = images->createFolder("screenshots");
    screenshots->createFile("game.png", 7168);
    screenshots->createFile("app.png", 6144);

    return root;
}