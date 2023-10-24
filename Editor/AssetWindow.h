///////// WORKING ON THIS ////////


#pragma once
#ifndef ASSET_WINDOW_H
#define ASSET_WINDOW_H

#include <vector>
#include <string>

class AssetWindow {
public:
    AssetWindow(std::vector<std::string>& assets);

    void Render();

private:
    std::vector<std::string>& assets;
};

#endif // ASSET_WINDOW_H