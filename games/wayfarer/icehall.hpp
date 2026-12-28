#pragma once
#include "vaultcraft.hpp"

namespace vaults::ice {
// A prism is cleaved along a bent spine, with alternating polished and
// frosted faces. The apex is a real point even in a view from underneath.
inline void shard(V a,V tip,float radius,int mat=Glacial,float tone=1){
    V d=tip-a;
    Frame f=along(a,tip);
    V lean=f.x*(radius*.157);
    const int n=6;
    for(int i=0;i<n;i++){
        V k=f.vec(radial(T*i/n)),l=f.vec(radial(T*(i+1)/n));
        float value=tone*(i%2?.79:1.07);
        auto side=[&](V v){return a+d*.682+v*(radius*.561)+lean;};
        ribbon(a+k*radius,a+l*radius,side(l),side(k),mat,value);
        triFace(side(k),side(l),tip,mat,value*1.26);
    }
}
inline void snowStar(){
    const V c=Y*15.1;
    {
        Scope ice({},spin(c,.177,Z,Clockwork));
        for(int i=0;i<6;i++){
            V d=radial(T*i/6+Pi*.5),v=cross(Z,d);
            rod(c,c+d*5.639,.172,Rime,6,.94,.118);
            shard(c+d*5.16,c+d*6.977,.536,Rime);
            shard(c+d*5.16,c+d*4.42,.536,Rime);
            for(float sign:signs){
                V t=v*sign;
                for(int k=0;k<4;k++){
                    V start=c+d*(1.281+k*.824);
                    float reach=2.11f-.231f*k;
                    V tip=start+(t*.736+d*.688)*reach;
                    rod(start,tip,.142,Rime,6,1,.052);
                    shard(tip-(tip-start)*.17,tip+(tip-start)*.189,.182,Crystal);
                    if(k<2){
                        V a=mixLinear(start,tip,.621f);
                        rod(a,a+t*.58+d*.156,.081,Rime,5,1,.033);
                        rod(a,a+d*.697,.075,Rime,5,1,.038);
                    }
                }
                V p=c+d*1.69;
                V side=c+d*.931+t*1.61;
                rod(p,side,.127,Rime,6);
                triFace(c+Z*.48,c+d*1.163,side-d*.177,Glacial,1.39);
            }
        }
        for(float sign:signs)shard(c,c+Z*(1.04*sign),.877,Rime);
        torus(c,Z,1.34,.049,Brass,36,5);
    }
    for(int j=0;j<2;j++){
        V n=norm(j?V{-.33,.93,.153}:V{.79,.5,.33});
        Scope orbit({},spin(c,j?.128:-.086,Y,Clockwork));
        const float radius=9.84+j*.88;
        torus(c,n,radius,.159,Patina,112,8);
        torus(c+n*.136,n,radius,.051,Brass,112,5);
        Frame f=along(O,n);
        for(int i=0;i<96;i++){
            V d=f.vec(radial(T*(i+.16)/96));
            V q=c+d*radius;
            if(i%12==0){
                ball(q,.271,Brass,9);disc(q,d,.436,.142,Patina,12);
                if(!i||i==48){
                    ball(q+d*.643,.466,Patina,10);
                    torus(q+d*.643,d,.468,.076,Brass,24,5);
                    ball(q+d*1.114,.154,Wick,8);
                }
            }else rod(q+n*.126,q+n*.126-d*(i%4?.232:.337),.027,Wick,4,.85);
        }
    }
    for(float sign:signs){
        disc(c+Y*(sign*8.111),Y,.41,.178,Brass,9);
        rod(c+Y*(sign*7.48),c+Y*(sign*8.62),.224,Patina,8,1,.16);
        ball(c+Y*(sign*8.75),.26,Crystal,8);
    }
    {
        Scope tall({},126);
        rod(c+Y*8.93,c+Y*36,.076,Brass,8);
        for(int i=0;i<3;i++){
            V p=c+Y*(11.3+i*4.1);
            torus(p,Y,1.124+i*.564,.071,Brass,32,6);
            for(int k=0;k<6;k++)filament(p,p+az(T*k/6)*(1.12+i*.56),.036,Copper);
        }
    }
    illuminate(c-Y*6.61,-18);
}

inline void grotto(){
    Scope walls({},126);
    // A broken, fluted bowl under a continuous domed roof. Carve alternating
    // pointed niches into the wall through the angular radius field.
    const int sectors=18;
    auto pointAt=[](float a,float h){
        float ridge=powf(fabsf(cosf(9*a)),7);
        float wave=noise2(12*sinf(a)+h*.023,12*cosf(a)+h*.042);
        float radius=56+wave*4.3f-4.9f*ridge-2.4f*cosf(3*a+h*.187);
        radius-=ease(23,53,h)*(radius-6.8f);
        return az(a)*radius+Y*h;
    };
    const int n=sectors*14;
    for(int k=0;k<n;k++){
        float a=k*T/n,b=(k+1)*T/n;
        for(int t=0;t<19;t++){
            float y=-3+t*2.9474f,h=y+2.9474f;
            V p=pointAt(a,y),q=pointAt(b,y),r=pointAt(b,h),s=pointAt(a,h);
            int m=(t==0||t==1)?Glacial:Permafrost;
            float tone=.74f+.35f*noise2(p.x*.071,p.z*.137+y*.084);
            triFace(p,r,q,m,tone);
            triFace(r,p,s,m,tone*.886);
        }
    }
    disc(Y*54,Y,10.4,.376,Skylight,49);
    torus(Y*52,Y,8.1,.61,Rime,56,6);
    for(int j=0;j<sectors;j++){
        float angle=T*j/sectors;
        V d=az(angle),t=cross(Y,d),p=d*48;
        V q=p+Y*22.8;
        rod(p-Y*4,q,2.37,Permafrost,8,.88,1.47);
        for(float side:signs){
            V a=p+t*(side*1.788);
            V b=q+t*side*1.042;
            V cap=az(angle+Pi/sectors*side)*45.3+Y*(27.4+3.1*(j%2));
            rod(a-Y*2,b,.718,Vein,6,.87,.412);
            cord(b,b+Y*3.4,cap-t*side*2.7-Y*.41,cap,.744,Glacial,11,6,.87,.47);
        }
        cord(q,q+Y*13.5,d*28+Y*48.4,d*6.67+Y*51.6,1.52,Vein,17,7,.814,.57);
        V m=az(angle+Pi/sectors);
        V w=cross(Y,m);
        V window=m*52.99;
        const float height=j%2?20.8:26.2;
        arch(window,w,4.354,height,.83,Permafrost,Crystal,17);
        for(int i=-3;i<=3;i++){
            V a=window+w*i*1.05;
            float y=height-2.f-.681f*abs(i);
            shard(a-Y*3,a+Y*y,rnd(.73,1.54),i%2?Vein:Glacial);
        }
        for(int i=0;i<13;i++){
            V a=window+w*rnd(-5.8,5.8)-m*rnd(1,5);
            shard(a-Y*2,a+Y*rnd(2,12)-m*1.89,rnd(.49,1.73),i%3?Glacial:Permafrost);
        }
        for(int i=0;i<17;i++){
            V a=(p+Y*rnd(26,34))+t*rnd(-5.7,5.7)-d*rnd(.5,6.6);
            V tip=a-Y*rnd(1,10.6)-t*rnd(0,2);
            if(tip.z>30&&fabsf(tip.x)<12)tip.y=std::max(24.63f,tip.y);
            shard(a,tip,rnd(.26,1.37),i%5?Vein:Glacial);
        }
    }
    for(int i=0;i<367;i++){
        float a=i*2.39996f;
        float h=rnd(35,52);
        V p=pointAt(a,h)-az(a)*rnd(0,2);
        shard(p,p-Y*rnd(2,10)-az(a)*rnd(.3,2.2),rnd(.18,1.68),i%4?Glacial:Permafrost);
    }
}

inline void catacombs(){
    // Three continuous ice tubes arc directly over the traversable ribbons.
    for(const auto& e:roads){
        if(e.kind!=Tunnel)continue;
        const int last=int(e.points.size())-1;
        const float width=e.width+.91f;
        Scope shell({},13);
        int first=1,end=last-1;
        while(first<last && distance2D(e.points[first],center(e.from))<sites[e.from].radius+.15f)first++;
        while(end>first && distance2D(e.points[end],center(e.to))<sites[e.to].radius+.15f)end--;
        for(int k=first;k<end;k++){
            auto at=[&](int i,int j){
                float a=Pi*j/12;
                float w=width+.347f*sinf(2.47f*j+1.67f*i);
                return e.points[i]+sideOf(e.points,i)*cosf(a)*w+Y*(sinf(a)*4.9+.33);
            };
            for(int j=0;j<12;j++){
                V a=at(k,j),b=at(k,j+1),c=at(k+1,j+1),d=at(k+1,j);
                triFace(a,b,c,Glacial,.87);
                triFace(a,c,d,Vein);
                if(k==first||k==end-1||k%4==2){
                    rod(a,b,.29,Permafrost,6);
                    if(j>2&&j<10&&j%2==0)shard(a,a-Y*rnd(.31,1.57),rnd(.13,.35),Rime);
                }
            }
            if(k%4==2)illuminate(at(k,6)-Y*.55,-4.9);
        }
    }
}
inline void stones(){
    Scope backdrop({},126);
    for(int i=0;i<165;i++){
        V p=az(i*2.39996)*rnd(8,47);
        float r=rnd(.58,2.63);
        if(nearest(p)<r+.49)continue;
        disc(p,Y,r,.331,Glacial,7,.87);
        disc(p+Y*.15,Y,r*.98,.103,Snow,7,1.1);
        if(i%4==2){
            scatter(SnowBoulder,p+Y*.17,i,r*.58,r*.72);
            cluster(p+Y*.19,r*1.68,Glacial);
        }
    }
    for(int id:{1,2,4,5,6,9,10,11,12,13,14,16,17}){
        const auto& s=sites[id];
        for(int i=0;i<18;i++){
            V d=az(i*T/18);
            V p=s.p+d*(s.radius+.25f);
            if(!clearAt(p,.81))continue;
            float h=(id==11?7.4:3.4)*(.35f+.67f*rnd());
            if(id==2||id==1)h*=.47;
            shard(p-Y*.48,p+d*.56+Y*h,h*.198,i%3?Glacial:Vein);
            scatter(SnowBoulder,p-Y*.379,i,.69,.73);
        }
    }
    // Below the north platform, a fluted blue icefall and a row of strings.
    for(int i=-16;i<=16;i++){
        V p=V{-9,0,-38.63}+X*i*.97+Z*(.72*sinf(i*.42));
        float h=23+3.2f*sinf(i*.81);
        shard(p+Y*h,p+Y*rnd(1.1,4.4),rnd(.61,1.575),i%6?Glacial:Rime);
    }
    V m=center(12);
    for(int i=-6;i<=6;i++){
        V p=m+V{.417f*i,5,-5.04};
        if(!clearAt(p-Y*4.8,.453))continue;
        rod(p+Y*1.32,p-Y*(4.03-.42*abs(i)),.142,Glacial,8,1,.09);
        ball(p-Y*(4.03-.42*abs(i)),.187,Brass,7);
    }
}
inline void causeways(){
    // Each bracket holds the same bridge as the column below it. Stop the
    // springing line short of walkers and arches on the next level down.
    Scope ribs({},13);
    for(const auto& e:roads){
        if(e.kind==Tunnel)continue;
        const int n=int(e.points.size())-1;
        auto& t=e.points;
        for(int i=2;i<n;i+=6){
            V p=t[i];
            if(p.y<5||distance2D(p,t[0])<sites[e.from].radius+.6f||
               distance2D(p,t[n])<sites[e.to].radius+.6f)continue;
            V side=sideOf(t,i);
            if(!clearDrop(p,p.y-3.93,.62))continue;
            const V root=p-Y*3.43;
            rod(root,p-Y*.49,.491,Vein,8,.78,.748);
            for(float s:signs)for(float r:signs){
                int k=std::clamp(i+int(4*s),0,n);
                V upper=t[k]-Y*.67+sideOf(t,k)*(r*e.width*.74);
                V middle=mixLinear(root,upper,.5f)+Y*.28;
                V start=root+side*r*.27;
                if(!clearDrop(middle+Y*.56,middle.y-.71,.53))continue;
                cord(start,root+Y*2.87+side*r*.44,upper-(upper-p)*.37,upper,.403,Glacial,9,6,.966,.17);
            }
        }
        for(int i=1;i<n;i++){
            V p=t[i];if(p.y<8.f||i%3==0)continue;
            if(distance2D(p,t[0])<sites[e.from].radius||
               distance2D(p,t[n])<sites[e.to].radius)continue;
            for(float s:signs){
                V q=p+sideOf(t,i)*(e.width*s)-Y*.21;
                float h=rnd(1,2.77);
                if(clearDrop(q,q.y-h,.21))shard(q,q-Y*h,rnd(.19,.364),Glacial);
            }
        }
    }
}
inline void outcrops(){
    Scope outer({},126);
    for(int j=0;j<121;j++){
        V d=az(j*T/121),q=d*rnd(34,49);
        float w=std::min(nearest(q)*.64f,rnd(1.81,5.36));
        if(w<1.74f)continue;
        float h=w*rnd(1.66,3.37);
        crag(q-Y*.653,w,h,Permafrost,.84,11,.153,.38);
        orb(q+Y*(h-.83),V{w*.635f,.879f,w*.655f},Snow,8,.823);
        for(int i=0;i<3;i++){
            V start=q+az(i*T/3)*w*.481+Y*(h*.78);
            shard(start,start+Y*(h*rnd(.39,.77))+d*rnd(.58,1.4),w*.311,i?Vein:Glacial);
        }
    }
}
inline void build(){
    grotto();catacombs();snowStar();stones();causeways();outcrops();
}
} // namespace vaults::ice
