#include "strata/spec/t4_df.hpp"
#include <cassert>
#include <cmath>
#include <cstdio>
int main() {
    using strata::spec::t4_df_extend;
    float high[]={.99f,.99f,.99f}, low[]={.01f,.01f,.01f}, bad[]={.9f,NAN,.7f};
    assert(t4_df_extend(nullptr,1,1)==1 && t4_df_extend(high,1,1)==4);
    assert(t4_df_extend(low,1,1)==1 && t4_df_extend(bad,2,1)==2);
    int count=0;
    for(int a=0;a<=10;++a) for(int b=0;b<=10;++b) for(int c=0;c<=10;++c) {
        float p[]={a/10.f,b/10.f,c/10.f};
        for(int w=1;w<=4;++w) {
            int k=t4_df_extend(p,w,1);
            assert(k>=w && k<=4 && t4_df_extend(p,w,0)==w);
            ++count;
        }
    }
    std::printf("%d cases passed\n",count);
}
