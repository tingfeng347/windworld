#pragma once
#include "world.hpp"

namespace papercrane {
// A folded courier made from a single pair of kite-shaped wings. Model +Z
// points toward the beak. The wing hinges lie along the folds at x=±.143.
inline void crease(V a,V b,int color=Brass,float r=.009){
    filament(a,b,r,color);
}
inline void fold(V a,V b,V c,int material,float brightness=1){
    if(cross(b-a,c-a).y<0)std::swap(b,c);
    triFace(a,b,c,material,brightness);
}
inline void wing(float s,int trim){
    Scope flap({},s<0?25:26);
    V root=X*(s*.143)+Y*.112;
    V a=root+Z*.35,b=root-Z*.343;
    V tip{1.576f*s,.209,.478},heel{.716f*s,.015,-.512};
    V mid{.538f*s,.191,.052};
    V stripe=mixLinear(tip,heel,.746f);
    V stripe2=mixLinear(tip,heel,.871f);
    fold(a,tip,mid,Pearl);
    fold(b,mid,a,Linen,.991);
    fold(b,mid,heel,Weave);
    fold(mid,tip,stripe,Linen,.955);
    fold(mid,stripe,stripe2,trim);
    fold(mid,stripe2,heel,Pearl,.87);
    for(auto p:{a,tip,heel})crease(p,mid,Copper,.007);
    crease(a,tip);crease(tip,heel);crease(b,heel);
    // One colored folded corner, traced back along the leading edge.
    V inner=mixLinear(tip,mid,.351f),edge=mixLinear(tip,a,.333f);
    fold(tip+Y*.012,edge+Y*.012,inner+Y*.012,trim);
    crease(inner+Y*.012,edge+Y*.012,Wick);
    V stitch=mixLinear(tip,heel,.26f);
    fold(tip+Y*.012,stitch+Y*.012,inner+Y*.012,trim);
    crease(inner+Y*.012,stitch+Y*.012,Wick);
    // Origami sun. Offset from the paper by the mesh's quantization step.
    V d=norm(tip-mid),up=norm(cross(d,stripe-mid));
    if(up.y<0)up=-up;
    V badge=mid*.429+tip*.271+stripe*.30+up*.014;
    disc(badge,up,.127,.014,trim,16);
    disc(badge+up*.014,up,.074,.013,Wick,12);
    torus(badge,up,.136,.01,Brass,14,4);
    // Four folded paper feathers. Attach the roots to the trailing edge
    // between the wingtip and heel, so even the loose ends articulate
    // with the same crease as their parent wing.
    for(int k=0;k<4;k++){
        float t=.169f+k*.188f;
        int m=int(QuillRed)+k;
        V left=mixLinear(tip,heel,t-.083f);
        V right=mixLinear(tip,heel,t+.083f);
        V center=mixLinear(tip,heel,t);
        V point=center+V{(.399f-.062f*k)*s,.019f*k,-.348f-.101f*k};
        V base=center+V{-.094f*s,.042f,.063f};
        V rib=mixLinear(base,point,.546)+Y*.064;
        fold(base,left,rib,m,.89);
        fold(left,point,rib,m,.69);
        fold(base,right,rib,m,1.12);
        fold(right,point,rib,m,1.043);
        V line=mixLinear(rib,point,.664);
        crease(rib+Y*.004,line+Y*.011,m,.011);
        V ink=badge+up*.038f;
        float angle=Pi*.5f*k+.78f;
        V across=norm(cross(up,d));
        V a=ink+d*(.083f*cosf(angle))+across*(.083f*sinf(angle));
        disc(a,up,.037,.016,m,12,1.041);
    }
}
inline void create(){
    Scope body({},24);
    int trim=std::array{Vermilion,Jade,Cobalt,Coral}[region];
    V prow=Z*.526-Y*.028,keel=-Y*.179,breast=Y*.251+Z*.156;
    V base=-Z*.529,tail=-Z*1.148+Y*.43;
    V crown=Z*.823+Y*.785,bill=Z*1.227+Y*.569;
    for(float s:signs){
        V a=X*(s*.143)+Y*.112+Z*.35,b=a-Z*.693;
        V side=X*(s*.208)-Y*.031-Z*.057;
        fold(prow,a,breast,Linen);
        fold(a,b,breast,Pearl);
        fold(b,breast,tail,Linen,s<0?.86:1.);
        fold(b,base,tail,Weave);
        fold(b,a,side,trim);fold(side,prow,a,Wheat);
        fold(side,base,b,trim);fold(prow,side,keel,Linen);
        fold(keel,side,base,Pearl);
        crease(a,b,Brass,.016);crease(b,tail,trim,.018);
        crease(breast,tail,Copper);
        V neck=crown+X*(.067*s)+V{0,-.136,.024};
        V jaw=neck+V{0,.049,.083};
        fold(prow,a,neck,Pearl);fold(a,neck,crown,Linen);
        fold(a,crown,breast,Weave);
        fold(crown,neck,jaw,trim);fold(jaw,bill,crown,Vermilion);
        fold(bill,neck,jaw,Midnight);
        crease(a,crown,Weave);
        ball(neck+X*(.007*s)+Y*.037,.026,Indigo,7);
        wing(s,trim);
    }
    crease(prow,crown,Linen,.019);
    crease(crown,bill,Brass,.012);
    torus(base,Y,.091,.017,Brass,12,5);
    V weight=base-Y*.232;
    crease(base,weight,Brass,.012);
    disc(weight,Y,.064,.112,Light,8);
    for(float k:{-1.f,1.f})disc(weight+Y*(k*.064),Y,.077,.023,Copper,8);
    Scope silk({},27);
    for(float s:signs){
        V last=weight+X*(s*.027)-Y*.054;
        for(int i=0;i<14;i++){
            float t=(i+1)/14.f;
            V q=weight+V{(.027f+.181f*t)*s,-.054f-.263f*t,-1.227f*t};
            V top=X*(.038*s),bottom=X*((.042-.022*t)*s);
            ribbon(last-top,last+top,q+bottom,q-bottom,i%6==4?Wick:trim);
            last=q;
        }
    }
}
} // namespace papercrane
