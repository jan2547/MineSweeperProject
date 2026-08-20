//
// Created by Pornchanok Nomrawi on 10/19/25.
//

#ifndef APPMANIFEST_H
#define APPMANIFEST_H

#include<Malena/Manifests/Manifest.h>

#include "SFML/Graphics/Image.hpp"

class AppManifest:public ml::Manifest
{
    public:
    //add enum
    enum class Images {MINESWEEPER};
    private:
    inline static const auto _=[]() {
    set(Images::MINESWEEPER,"assets/minesweep_cut.png");

        return 0;
    }();
};



#endif //APPMANIFEST_H
