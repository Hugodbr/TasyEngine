#include <tasy_rendering_backend_ogre.hpp>

int main(){
    tasy::rendering_backend_ogre og = tasy::rendering_backend_ogre{};
    og.init_ogre();
    while(og.update());
    og.end_ogre();
}