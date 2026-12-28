#pragma once
#include "world.hpp"
#include <array>

// The chart has its own level of detail. Its stations and trails are copied
// from the finished walkable maps, including extensions and bridge bends.
// Keep geometry in local map coordinates. The camera can then pick a station
// in exactly the same coordinates as the map and planner.
namespace starchart {
struct Survey {
    std::vector<Clearing> towns;
    std::vector<Path> routes;
};
inline std::array<Survey,4> land;
inline void survey(){land.at(region)={sites,roads};}
inline int district;
inline const Survey &here(){return land[district];}
inline V at(int i){return here().towns.at(i).p;}
inline int color(int a,int b,int c,int d){return std::array<int,4>{a,b,c,d}[district];}
inline int tag(int type){return 4*type+district;}
inline void thread(V a,V b,float radius,int mat,float f=1){
    if(len(a-b)>.002f)rod(a,b,radius,mat,4,f,radius,false);
}
inline void shard(V p,float r,float h,int mat,float light=1){
    const auto p0=point(p+Y*h,Y,mat,light),p1=point(p-Y*h,-Y,mat,light);
    for(int j=0;j<6;j++){
        V d=az(T*j/5);
        auto k=point(p+d*r,d,mat,light);
        if(j){tri(p0,k-1,k);tri(p1,k,k-1);}
    }
}
// Alternating dark stone, thin sediments, shattered edges, and a soft
// overhanging cap. The bottom is closed so a tilted view sees a solid.
inline void island(V p,float r,float depth,int wall,int top,float f=1,int n=11){
    float spin=rnd(0,T);
    V root=p+az(spin)*r*rnd(.05,.26)-Y*depth;
    auto bottom=point(root,-Y,wall,.44f*f),center=point(p,Y,top,f);
    for(int i=0;i<=n;i++){
        float a=spin+T*i/n;
        V d=az(a);
        float u=sin(5*a+.71f*spin),v=cosf(a*3+spin);
        V edge=p+d*r*(1+.114f*u+.093f*v);
        V foot=mixLinear(edge,root,.59f-.133f*u)+d*r*.18f;
        V cliff=edge+d*(.019f*r*v)-Y*depth*(.17f+.047f*u);
        auto k=point(foot,norm(d-Y*.58),wall, (.525f+.08f*u)*f);
        point(cliff,d,wall,(.912f+.127f*v)*f);
        point(edge-Y*.71f,d,wall,(.784f-.11f*u)*f);
        point(edge-Y*.83f+d*.192f,d,top,.674f*f);
        point(edge+d*.142f,Y,top,(1+.094f*u)*f);
        if(i){
            tri(bottom,k,k-5);
            for(int t=0;t<4;t++)quad(k-5+t,k+t,k+1+t,k-4+t);
            tri(center,k-1,k+4);
        }
    }
}
inline void cascade(V p,float w,float h){
    Scope s(move(p),tag(34));
    for(int i=0;i<9;i++){
        float x=(i-4)*w/9.f;
        auto top=X*x+Z*rnd(-.8f,.5f)+Y*rnd(-.43f,.76f);
        auto half=top-Y*h*.22f+Z*.95f,low=top-Y*h*rnd(.81f,1.04f)+Z*1.54f;
        auto edge=X*(w*.062f);
        float v=rnd(.7,1.2);
        int hue=i%3==0?Skylight:district==0?BlueIce:SeaGlass;
        ribbon(top-edge-Z*1.5f,top+edge-Z*1.5f,half+edge,half-edge,hue,v);
        ribbon(half-edge,half+edge,low+edge,low-edge,hue,v);
        for(int j=0;j<2;j++)shard(low+randV()*1.13f,.31f,.58f,Foam,v);
    }
}
inline void bed(){
    const int stone=color(Cliff,Indigo,Clay,Reef),grass=color(Snow,Myrtle,Sand,Grass);
    if(district!=3){
        // The valley floor follows a chain of low irregular shelves instead
        // of a rectangular cutout. Individual mountain tops remain distinct.
        for(int j=0;j<8;j++){
            V p=az(j*T/8+.24f)*46.f-Y*color(2,7,4,0);
            island(p,rnd(33,44),rnd(23,37),stone,color(Permafrost,Lagoon,Dune,Deck),.77f,15);
        }
        island(O-Y*color(2,7,4,0),51,36,stone,color(BlueIce,Pool,Dune,Deck),.89,18);
        // Split the rim into outcrops at the edge of the watershed. Leave
        // deep channels visible at the feet of the snow and forest roads.
        for(int i=0;i<79;i++){
            V d=az(i*T/79);
            auto q=d*rnd(69,84);
            float closest=999.f,level=1;
            for(const auto& town:here().towns){
                auto gap=flat(town.p-q);
                if(gap<closest){closest=gap;level=town.p.y;}
            }
            float h=std::min(level-2.f,rnd(.1f,6.6f))*ramp(38.f,5.f,closest);
            V crest=q+Y*(h-color(1,4,2,0));
            float r=rnd(3.41f,10.49f);
            island(crest,r,rnd(18,39),stone,color(AlpineWall,Grove,Clay,Deck),rnd(.75,1.11),7);
            island(crest+d*r*.86f-Y*rnd(2,8),r*.549f,rnd(16.5,32),stone,stone,.84f,5);
        }
    }
    for(const auto& site:here().towns){
        V p=site.p;
        float r=std::clamp(site.radius*1.2f+1.6f,6.5f,12.5f);
        if(district<3)r+=1.91f;
        float h=(district==3?14.f:23.f)+rnd(1.2f,9.65f)+std::max(0.f,p.y)*.61f;
        island(p-Y*.44f,r,h,stone,grass,rnd(.92f,1.096f));
        for(int j=0;j<6;j++){
            V d=az(j*1.0472f+rnd(-.23,.23));
            float k=rnd(1.87,4.1);
            V top=p+d*(r-k*.47f)-Y*rnd(.73f,4.8f);
            island(top,k,h*rnd(.38f,1.29f),stone,j%2?stone:grass,rnd(.72f,1.f),5);
        }
        if(district==0&&p.z<20&&p.y>14){
            V q=p-Z*r*.59f;
            crag(q-Y*5,r*.69f,rnd(8,15),Cliff,.132f,7,.39f);
        }
    }
}
// Keep the entire centre line, removing only collinear samples. Short
// spans stay curved and the bridge piers follow changes in grade.
inline void simplify(const std::vector<V> &samples,int a,int b,std::vector<V> &out){
    V p=samples[a],l=samples[b]-p;
    float best=.38f;int split=-1;
    for(int i=a+1;i<b;i++){
        V off=samples[i]-p;
        float deviation=len(off-l*sat(dot(off,l)/std::max(.0001f,dot(l,l))));
        if(deviation>best){best=deviation;split=i;}
    }
    if(split<0)out.push_back(samples[b]);
    else {simplify(samples,a,split,out);simplify(samples,split,b,out);}
}
inline void networks(){
    int index=0;
    for(const auto& route:here().routes){
        if(route.points.size()<2)throw std::runtime_error("chart route incomplete");
        std::vector<V> pts={route.points.front()};
        simplify(route.points,0,int(route.points.size())-1,pts);
        float width=std::clamp(route.width*.73f,.93f,1.76f);
        int surface=color(Track,Timber,Chalk,Deck);
        bool bridge=route.kind==Span||route.kind==Timberway;
        if(bridge)surface=district==3?Plank:color(Stone,Bark,Brick,Plank);
        // Thin golden filament down the centre marks every route, including
        // the shortcuts under a higher bridge.
        float run=0,spacing=bridge?6.4f:8.f;
        for(size_t k=1;k<pts.size();k++){
            auto a=pts[k-1]+Y*.34,b=pts[k]+Y*.34;
            auto dir=norm(b-a);
            if(flat(dir)<.01f){thread(a,b,.43f,Timber);continue;}
            V side=norm(cross(Y,dir));
            auto w=side*width;
            auto s=a-dir*.25f,t=b+dir*.25f;
            ribbon(s+w,t+w,t-w,s-w,surface,1.14f);
            for(auto m:signs)ribbon(s+w*m,t+w*m,t+w*m-Y*.85f,s+w*m-Y*.85f,surface,.652f);
            if(bridge)for(auto m:signs)thread(s+w*m+Y*.9,t+w*m+Y*.9,.124f,Brass);
            {
                Scope trail(move(O),tag(32));
                ribbon(s+side*.38f+Y*.093f,t+side*.38f+Y*.093f,t-side*.38f+Y*.093f,s-side*.38f+Y*.093f,
                       route.kind==Canal?SeaGlass:Honey,1.04f);
            }
            float l=len(b-a);
            for(;run<l;run+=spacing){
                V pier=a+dir*run;
                auto support=color(AlpineWall,Bark,Brick,Bark);
                if(district<3&&!bridge&&pier.y>1.24)
                    rod(pier-Y*.6f,pier-Y*(pier.y+8),width*.61f,support,5,.89f,width*.81f,false);
                if(bridge||(++index%3)==0){
                    V q=pier+w*((index&1)?1:-1);
                    thread(q-Y*.71f,q+Y*1.51f,.23f,support);
                    shard(q+Y*1.61f,.41f,.55f,Light,1.25f);
                }
            }
            run-=l;
        }
    }
    for(int i=0;i<int(here().towns.size());i++){
        Scope spot(move(at(i)),tag(i+1));
        bool key=!here().towns[i].action.empty();
        disc(Y*.55f,Y,key?2.33f:1.41f,.43f,key?Brass:Timber,9,1.01f);
        shard(Y*(key?2.381f:1.02f),key?1.142f:.84f,key?2.06f:.751f,key?Beacon:Letter,1.21f);
    }
}

inline void chalet(V p,float r,float angle=0){
    Scope village(move(p)*turn(Y,angle));
    int walls=color(Mahogany,Chestnut,Chalk,Porcelain);
    box(Y*r*.72f,V{2*r,1.44f*r,1.84f*r},walls,.944f);
    for(float s:signs){
        auto e=X*(s*1.32f)+Y*1.39f,spine=Y*2.38;
        auto normal=norm(V{s*.99f,1.32f,0});
        face((e-Z*1.23f)*r,(e+Z*1.23f)*r,(spine+Z*1.23f)*r,(spine-Z*1.23f)*r,normal,
             color(Snow,Russet,Lapis,Brick),1.053f);
        triFace((X+Y*1.42+Z*.921f*s)*r,(-X+Y*1.42+Z*.921f*s)*r,(spine+Z*.921f*s)*r,walls);
        for(float j:signs){
            panel((X*.514f*j+Z*.931f*s+Y*.78f)*r,X*.229f*r,Y*.404f*r,Light,1.21);
            panel((Z*.392f*j+X*1.01f*s+Y*.79f)*r,Z*.186f*r,Y*.274f*r,Light,1.21);
        }
    }
    box(V{.704f,1.87f,-.41f}*r,V{.415f,.967f,.44f}*r,Brick);
}
inline void fir(V p,float h){
    float tone=rnd(.65f,1.14f);
    thread(p-Y*.346,p+Y*h*.78,.219f,Bark);
    for(int i=0;i<3;i++){
        V a=p+Y*h*(.124f+.223f*i);
        float r=h*(.238f-i*.041f);
        rod(a,a+Y*h*.44f,r,Pine,5,tone,.05f,false);
        rod(a+Y*h*.055f,a+Y*h*.458f,r*.927f,i==2?Snow:Frost,5,tone,.021f,false);
    }
}
inline void turret(V p,float r,float height,int wall,int roof){
    auto e=p+Y*height;
    rod(p-Y*.38f,e,r*1.23f,wall,10,.87f,r);
    disc(e,Y,r*1.29f,.14f*r,Brass,12);
    rod(e,e+Y*r*1.18f,r*.847f,Light,9,1.095f);
    for(int i=0;i<9;i++){
        V a=e+az(i*T/9)*r*.881f;
        thread(a,a+Y*r*1.29f,.112f*r,wall);
    }
    auto hub=e+Y*r*1.24f;
    disc(hub,Y,r*1.29f,.19f*r,Brass,12);
    rod(hub,hub+Y*r*1.73f,r*1.339f,roof,10,.985f,.04f);
    shard(hub+Y*r*1.77f,r*.18f,r*.58f,GoldLeaf);
}
inline void dome(V p,float r,int wall,int m){
    auto o=p+Y*r*1.19f;
    rod(p-Y*.41f,o,r,wall,16);
    for(int j=0;j<15;j++){
        auto q=p+az(T*j/15)*r*.99f+Y*r*.627f;
        rod(q-Y*r*.278f,q+Y*r*.28f,r*.123f,Light,5,1.2f);
    }
    orb(o,{r*1.08f,r*.968f,r*1.08f},m,16,1.056f);
    for(int j=0;j<10;j++){
        V d=az(j*T/10);
        V prev=o+d*r*1.091f;
        for(int k=1;k<=6;k++){
            float a=Pi*k/12;
            auto next=o+(d*cosf(a)*1.093f+Y*sinf(a)*.982f)*r;
            thread(prev,next,r*.0231f,Brass,1.14);
            prev=next;
        }
    }
    torus(o,Y,r*1.071f,r*.075f,Brass,20,4);
    shard(o+Y*r*1.173f,r*.101f,r*.514f,GoldLeaf,1.13);
}
inline void highlands(){
    for(int i=0;i<17;i++){
        float z=-73-rnd(0,10);
        auto p=V{-79+i*9.1f,rnd(-7,4),z};
        float h=28+43*bell((p.x+24)*.036f)+rnd(-9,8);
        crag(p,21,h,Cliff,.071f,12,.32f);
        for(int j=0;j<3;j++)crag(p+randV()*12,10,h*rnd(.31f,.81f),Cliff,.042f,7,.31f);
    }
    for(int i=0;i<8;i++){
        float a=1.88f+.27f*i;
        V q=V{-18,7,-68}+az(a)*17;
        crag(q,13,32+24*bell((q.x+13)*.1),Cliff,.031f,10,.49f,1.12f);
    }
    for(int i:{2,3,4,6,7,12,21,23,27,29}){
        for(int k=0;k<3;k++){
            float a=.84f+k*1.947f;
            chalet(at(i)+az(a)*rnd(4.8f,7.3f),rnd(1.7f,2.75f),a*.73f);
        }
    }
    for(int i:{0,1,2,3,4,5,6,12,14,15,19,21,23,24,27,28}){
        for(int k=0;k<6;k++)fir(at(i)+az(k*1.28)*rnd(6,10),rnd(4.25,10.94));
    }
    for(int i:{9,11,20,22,25,26}){
        auto q=at(i);
        for(int j=0;j<7;j++){
            auto p=q+az(1.284f*j)*rnd(4,8);
            auto top=p+Y*rnd(4,18)+randV()*3.1;
            rod(p-Y*1.69f,top,rnd(.83,2.41),j%2?BlueIce:Crystal,5,rnd(.77f,1.05f),.054f);
        }
    }
    disc(at(10),Y,9.84f,.442f,Glacial,18,1.11f);
    cascade(at(20)+Z*9.53,6.f,25.f);
    cascade(at(27)+Z*10.2,3.8f,29.f);
    turret(at(15)-X*4,3,16,Chalk,Indigo);
    auto observatory=at(17);
    dome(observatory,10.f,Stone,Track);
    V scope=observatory+Y*15,axis=norm(X*1.14f+Y*.58f+Z*.77f);
    rod(scope,scope+axis*18.f,2.01f,Copper,12,1.f,3.32f);
    disc(scope+axis*18.1f,axis,3.827f,1.82f,Brass,12);
    disc(scope+axis*19.12f,axis,3.08f,.33f,Beacon,12,1.51);
    auto a=at(4)+Y*18,b=at(15)+Y*16;
    thread(at(4),a,.67f,Metal);
    for(int i=0;i<=12;i++){
        float t=i/12.f;
        auto sample=[&](float u){return mixLinear(a,b,u)-Y*(sin(u*Pi)*4.4f);};
        if(i)thread(sample(t),sample(t-1/12.f),.168f,Ink);
        if(i%4==2){
            V p=sample(t);
            thread(p,p-Y*3,.23f,Brass);
            box(p-Y*4,{4,3,3.5f},Brick);
            box(p-Y*3.31f,{4.23f,.94f,3.68f},Light);
        }
    }
}
inline void leaves(V p,float r,int mat){
    orb(p,{r,r*.547f,r*.92f},mat,7,rnd(.87f,1.19f));
    for(int j=0;j<5;j++){
        float k=r*rnd(.32f,.644f);
        V clump=p+az(j*T/5)*(.71f*r)+Y*r*rnd(-.14f,.27f);
        orb(clump,{k,k*.71f,k},mat,6,rnd(.81f,1.22f));
        if(r>8){
            for(int m=0;m<18;m++){
                float a=m*2.399963f,u=(m+.23f)/18;
                V d=az(a)*sqrtf(1-u*u)+Y*.745f*u;
                float s=k*rnd(.181f,.389f);
                V q=clump+d*k;
                orb(q,{s,s*.63f,s},m%5?mat:m%2?Sprig:Needle,5,rnd(.89f,1.254f));
                if(m%3==0)shard(q+X*s-Y*.31f,.27f,.364f,Spore,.96f);
            }
        }else for(int m=0;m<3;m++){
            V d=az(m*2.4f);
            shard(clump+d*k*.61f+Y*k*.417f,k*.46f,k*.37f,mat,rnd(1.02f,1.42f));
        }
    }
}
inline void lotusFlower(V p,float r){
    for(int j=0;j<12;j++){
        auto d=az(j*T/12);
        V a=p+d*r*.17f;
        auto b=p+(d*(j%2?.86f:.58f)+Y*(j%2?.63f:.86f))*r;
        egg(a,b,r*.211f,r*.137f,j%2?Cap:Petal,5,1.25f);
    }
    shard(p+Y*r*.323f,r*.28f,r*.36f,Spore);
}
inline void woodland(){
    for(int i:{2,3,4,6,7,12,13,14,16,17,18,20,21,23,27,28,29}){
        for(int k=0;k<3;k++){
            auto p=at(i)+az(1.96f*k-.44f)*6.5;
            float h=rnd(6.4f,15.f);
            rod(p,p+Y*h,1.16f,Bark,6,.93f,.6f);
            leaves(p+Y*h,rnd(3.4f,8.1f),k==0?Myrtle:k==1?Grove:Pine);
        }
    }
    V heart=at(19);
    rod(heart-Y*10,heart+Y*49,9.66f,Trunk,14,.921f,5.23f);
    for(int j=0;j<13;j++){
        V d=az(T*j/13+.17f);
        V root=heart+d*16-Y*2;
        rod(heart+Y*11,root,4.45f,Bark,6,1.12f,.65f);
        V a=heart+Y*rnd(16.f,34.f),b=a+d*18+Y*6+randV()*3;
        V canopy=b+d*rnd(8.f,21.f)+Y*rnd(8.f,20.f);
        rod(a,b,4.676f,Bark,7,1.124f,2.36f);
        rod(b,canopy,2.48f,Bark,6,1.01f,1.05f);
        leaves(canopy,rnd(11.5f,17.8f),j%2?Myrtle:Pine);
        auto lantern=b+d*.63f-Y*3.86;
        thread(b,lantern,.15,Brass);
        shard(lantern,1.04f,1.99f,Light,1.229f);
    }
    leaves(heart+Y*62,19,Myrtle);
    for(int j=0;j<3;j++){
        V branch=heart+Y*(j*10+5);
        disc(branch,Y,13-j,1.85,Timber,17);
        for(int k=0;k<5;k++){
            auto d=az(k*T/5+j*.37f);
            chalet(branch+d*(9.f-j)+Y*.82f,2.715f,k*T/5+j*.37f);
        }
        torus(branch+Y*.61f,Y,12.93f-j,.32f,Light,18,4,1.28f);
    }
    for(int j=0;j<61;j++){
        V root=heart+az(j*2.4f)*rnd(7,21)+Y*rnd(25,45);
        V low=root-Y*rnd(8,19)+randV()*.669f;
        thread(root,low,.165,Needle);
        for(int k=0;k<5;k++){
            auto p=mixLinear(root,low,(k+1)*.2f);
            shard(p+X*((k%2?1:-1)*.454f),.68f,1.36f,k%2?Myrtle:Sprig);
        }
        if(j%5==0)shard(low-Y,1.07f,1.49f,Light);
    }
    for(int i:{5,8,9,10,11,24,25}){
        auto p=at(i);
        disc(p,Y,9.047f,.68f,Pool,17);
        lotusFlower(p+X*2+Z,rnd(5,8));
    }
    for(int j:{9,15,20,24,25,28}){
        V a=at(j)+Z*9.28;
        if(j==9||j==15){
            island(a+Y*18-Z*6,7,29,Stone,Myrtle);
            a+=Y*18;
        }
        cascade(a,j==9?9.71:5.6,rnd(24,41));
    }
    for(int i:{2,4,7,13,21,27})chalet(at(i)-X*3,3.247f,-.51);
}

inline void aqueduct(V a,V b){
    auto d=norm(horizontal(b-a)),side=norm(cross(Y,d));
    int n=std::max(1,int(len(b-a)/9));
    for(int i=0;i<n;i++){
        V p=mixLinear(a,b,float(i)/n),q=mixLinear(a,b,float(i+1)/n);
        rod(p-Y*29,p-Y*.48,1.91f,Clay,7,1.17f,1.32f);
        rod(p-Y*4.23,p-Y*1.1f,1.41f,Chalk,7,.921f,2.41f);
        beam(p-Y,q-Y,3.37f,Chalk,Y,1.75f);
        beam(p,q,2.95f,Oasis,Y,.31f,1.32f);
        for(auto s:signs)thread(p+side*s*1.72f,q+side*s*1.72f,.215f,GoldLeaf);
        V prev=p-Y*7.66f;
        for(int j=1;j<=7;j++){
            float theta=Pi*j/7;
            V next=mixLinear(p,q,.5f-.5f*cosf(theta))-Y*(7.66f-sinf(theta)*5.71f);
            beam(prev,next,3.14f,Brick,side,1.61f,1.13f);prev=next;
        }
    }
}
inline void metropolis(){
    for(int i:{0,1,2,3,4,5,7,10,11,12,13,14,15,16,17,19,23,26}){
        auto p=at(i);
        for(int k=0;k<7;k++){
            auto u=p+az(k*2.411f)*rnd(4.f,10.7f);
            float h=rnd(2.12f,7.51f),w=rnd(2.21f,5.73f);
            box(u+Y*(h*.5f-.71f),{w,h+1.42f,w},k%2?Clay:Chalk,.911f);
            box(u+Y*h,{w+.66f,.51f,w+.6f},k%4?Sand:Tile,1.01f);
            for(float s:signs)panel(u+X*(w*.228*s)+Y*(h*.6)+Z*(w*.51f),X*.391,Y*.664,Light);
        }
    }
    for(int i:{1,3,10,13,17,19,23})dome(at(i)+Y*1.1f,5.41f,Chalk,i%2?Tile:Lapis);
    auto temple=at(14);
    dome(temple+Y*4,10.18f,Porcelain,Midnight);
    for(float s:signs)for(float z:signs){
        auto p=temple+X*11.83*s+Z*9.81*z;
        turret(p,2.19f,z>0?16.16f:25.3f,Chalk,Lapis);
        dome(p+X*s*4+Y*3.2,3.581,Chalk,Tile);
    }
    turret(at(4),2.18f,21.7,Chalk,Lapis);turret(at(11),3.26f,21.7,Chalk,Lapis);
    auto sun=at(18)+Y*23;
    thread(at(18),sun,2.39f,Brass);
    for(float r:{11.83f,14.27f})torus(sun,Z,r,.64f,GoldLeaf,41,5,1.28f);
    for(int j=0;j<24;j++){
        auto d=radial(T*j/24);
        rod(sun+d*13,sun+d*(j%2?17.21f:19.18f),.83f,Sunlight,5,1.38f,.041f);
    }
    disc(sun,Z,5.6f,1.5f,Light,19,1.49f);
    aqueduct(at(22)+Y*11,at(4)+Y*13);
    aqueduct(at(4)+Y*13,at(5)+Y*12);
    aqueduct(at(5)+Y*12,at(12)+Y*11);
    aqueduct(at(12)+Y*11,at(10)+Y*13);
    for(int j=0;j<26;j++){
        float a=j*2.39996f;
        V p=az(a)*rnd(58,75);
        if(p.z>36||p.x>42||p.x<-65){
            float r=rnd(2.6f,6.11f),h=rnd(3.6f,13.f);
            auto q=p+Y*h;
            island(q,r,21,Brick,Sand,.94f,7);
            for(int k=0;k<3;k++)disc(q-Y*(1.52f*k+.71f),Y,r*(1.08f-.04f*k),.31f,Clay,7,1.19f);
        }
    }
    for(int i:{8,9,20,21,22,25}){
        for(int j=0;j<3;j++){
            auto p=at(i)+az(j*T/3)*6;
            thread(p,p+Y*6.4,.461,Trunk);
            for(int k=0;k<6;k++){
                auto d=az(k*T/6);
                V a=p+Y*6.2;
                triFace(a,a+d*4.24+Y*.28f,a+d*2+cross(d,Y)*1.36f+Y*2.24f,Sprig,1.14f);
            }
        }
    }
    cascade(at(8)+Z*10.32,5.1,18.f);
    cascade(at(22)+Y*11+Z*1.1,3.7f,33.f);
}

inline void airyShip(V p,float scale,float angle){
    Scope s(move(p)*turn(Y,angle)*Frame{X*scale,Y*scale,Z*scale,O},tag(35));
    orb(O,{8.31f,2.59f,3.53f},Bark,12);
    box(Y*1.31f,{14.51f,.63f,6.72f},Brass);
    for(int k=-2;k<3;k++)for(float side:signs)
        shard(X*(k*2.25)+Z*3.337*side+Y*.613,.449,.555,Light);
    rod(-Y,Y*17,.534f,Brass,6,1.11f,.211f);
    for(float side:signs){
        auto a=Y*(side>0?16.31f:12.73f),b=Y*3+X*side*8.29f;
        for(int i=0;i<5;i++){
            float u=i*.2f,v=u+.2f;
            auto curve=[&](float t){return mixLinear(a,b,t)+Z*(sinf(t*Pi)*2.1f);};
            auto seam=[&](float t){return mixLinear(a,Y*3,t)+Z*(sinf(t*Pi)*1.3f);};
            ribbon(curve(u),curve(v),seam(v),seam(u),i==3?CrimsonSail:CanvasSail,.991f);
        }
        thread(a,b,.127f,Brass);
    }
    triFace(Y*17,Y*15,Y*16-X*5,CrimsonSail,1.511);
}
inline void windmill(V p,float size,int i){
    Scope s(move(p)*Frame{X*size,Y*size,Z*size,O});
    rod(-Y,Y*13,4.21f,Porcelain,12,1.1,2.813f);
    disc(Y*13,Y,3.7f,1.5f,Chestnut,12);
    rod(Y*13.4,Y*19.3,4.9f,Brick,11,1.11f,.19f);
    for(float side:signs){
        panel(X*side*2+Y*8+Z*3,X*.537f,Y*1.387f,Midnight);
        panel(-X*side*2+Y*4.75+Z*3.28,X*.547f,Y*.786f,Light);
    }
    auto c=Y*13+Z*5.31;
    Scope sails(move(c),tag(36+i));
    rod(-Z*3,Z*1.45,1.16f,Brass,10);
    for(int j=0;j<4;j++){
        V a=radial(j*Pi*.5f+.536f),b=cross(Z,a);
        thread(a*.4f,a*11.19,.371f,Bark);
        ribbon(a*3,a*11.1f,a*11.1f+b*2.73f+Z*.81f,a*3+b*1.23f+Z*.38f,CanvasSail,1.149f);
        for(int k=0;k<5;k++){
            V p=a*(4.5f+1.41f*k);thread(p,p+b*(1.5f+k*.264f)+Z*.81f,.114,Timber);
        }
    }
}
inline void archipelago(){
    for(int i:{0,1,2,7,8,9,11,13,14,15,16,20,21,23,24,26,27,28}){
        for(int k=0;k<4;k++){
            V p=at(i)+az(k*2.41f)*rnd(5.8f,8.26f);
            V top=p+Y*rnd(4.51,7.8);
            thread(p-Y,top,.58f,Bark);
            leaves(top,rnd(2.3f,4.68f),k%3==0?Myrtle:k%3==1?Bloom:Violet);
        }
        if(i%2)chalet(at(i)-X*2,2.72,.36f);
    }
    for(int i:{2,16,20,21})turret(at(i)+X*2,2.8f,17.5f,Porcelain,Brick);
    windmill(at(4),1.53,0);windmill(at(11),1.05,1);windmill(at(24),.899,2);
    airyShip(at(5)+Y*3.6f,1.245,-.29);
    airyShip(at(18)-Y*8,1.f,.34);airyShip(at(17)+X*8+Y*11,.731,-.51);
    airyShip(at(22)+X*16+Y*11,1.082,-.462);
    for(int i:{0,1,8,9,11,14,24,26,28})cascade(at(i)+Z*8.71f,3.71f,rnd(19,33));
    auto star=at(16);
    for(int k=0;k<3;k++){
        auto q=star+X*(-9.f-k*4.2f);
        thread(q-Y*2,q+Y*(21-4*k),.377f,Brass);
        triFace(q+Y*(21-4*k),q+Y*(16-4*k),q+Y*(18-4*k)+X*12,k==0?CrimsonSail:Sail);
    }
}
inline void compass(){
    Scope heart(move(O),240);
    torus(O,Y,16.6f,.383f,GoldLeaf,56,4,1.16f);
    torus(O,Y,17.74f,.214f,Brass,60,4);
    torus(O,X,13.6f,.246f,Copper,44,4);
    for(float v:signs)shard(Y*15*v,1.42f,3.55f,GoldLeaf,1.26);
    thread(Y*16,-Y*16,.297,Brass);
    for(int i=0;i<48;i++){
        auto r=az(i*T/48);
        thread(r*15.219,r*(i%6?16.68f:18.98f),i%6?.145:.321,i%6?Brass:Light,1.19);
    }
    {
        Scope compass(turn(X,.633f),244);
        torus(O,Z,11,.331f,Brass,46,4,1.14);
        disc(O,Z,8.149f,.72f,Midnight,32);
        for(int i=0;i<8;i++){
            auto axis=radial(T*i/8),edge=cross(Z,axis);
            V a=Z*2.02f,b=axis*(i%2?8.688f:13.41f)+Z*.52f;
            triFace(a,b,axis*3.11f+edge*2.13f+Z*.742f,GoldLeaf,1.36);
            triFace(a,axis*3.11f-edge*2.13f+Z*.742f,b,Copper,.97);
        }
        ball(Z*2.35f,1.39f,ArcGem,10,1.42);
    }
    Scope crane(move(O),248);
    V head={4.32,1.71f,0};
    for(float s:signs){
        auto side=Z*.87*s;
        triFace(-X*4.19f,Y*.82f,side,Vellum,1.26f);
        triFace(side,Y*.82f,head,Alabaster,1.22f);
        triFace(side,head,X*1.08f-Y*1.38f,Letter);
        triFace(-X*4.19f,side,X*1.08f-Y*1.38f,CanvasSail);
        triFace(head,head+X*.99f-Y*.64f,head-X*.86f-Y*.81f,GoldLeaf);
        Scope wing(move(O),s>0?249:250);
        triFace(-X*1.65f+side,side*5.18-Y*.51f-X*2.14f,X*1.88+side,Letter,1.19f);
        triFace(side*5.18-Y*.51f-X*2.14f,X*1.88+side,X*.49f+side*4.1f-Y*.73f,White);
    }
}
inline void assemble(){
    seed=4391156;
    for(district=0;district<4;district++){
        if(here().towns.empty()||here().towns.size()>30)throw std::runtime_error("chart station tag range");
        Scope map(move(O),tag(0));
        bed();networks();
        if(!district)highlands();
        else if(district==1)woodland();
        else if(district==2)metropolis();
        else archipelago();
    }
    compass();
}
}
