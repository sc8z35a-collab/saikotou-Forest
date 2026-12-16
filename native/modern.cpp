#include "modern.hpp"
namespace isle::yard {
void modernHome(Vessel& v,int k){
    Villa h(v);
    if(k==0)h.facets();
    if(k==1)h.overlook();
    if(k==2)h.solarium();
}
}
