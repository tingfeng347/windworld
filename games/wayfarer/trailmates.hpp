#pragma once
#include "world.hpp"

// Field guides. All coordinates below are meters in a forward-facing (+Z)
// bind pose. The same skeleton is used at the door, in motion and in the
// inspection camera. No parked animal is baked into the terrain.
namespace friends {
enum Rig { Coat=160,Head=161,EarL,EarR,Shoulder=164,Elbow=168,Paw=172,Tail=176,
           Eyes=177,Throat=178,Feathers=179,WingL=180,WingR,TipL,TipR };
constexpr V head{0,.756f,.359f};
constexpr V croup{0,.482f,-.284f};
inline void tuft(V base,V tip,float w,float d,int mat,float f=1,V ref=Y){
    auto z=norm(tip-base);
    auto right=norm(cross(z,std::abs(dot(z,ref))>.981f?Z:ref)),up=cross(right,z);
    V mid=mixLinear(base,tip,.437f);
    V a=mid+up*d,b=mid+right*w,c=mid-up*d,e=mid-right*w;
    triFace(a,b,tip,mat,f);triFace(b,c,tip,mat,f*.945);
    triFace(c,e,tip,mat,f*.871);triFace(e,a,tip,mat,f*.96);
    triFace(b,a,base,mat,f);triFace(c,b,base,mat,f*.884);
    triFace(e,c,base,mat,f*.948);triFace(a,e,base,mat,f*.932);
}
inline void eyes(V p,float s,float out,float w,float h,int iris,bool slit=false){
    Scope eye(move(p)*turn(Y,s*out)*turn(Z,s*(slit?.126f:.195f)),Eyes);
    // A curved almond surrounds the iris, the outside corner runs into
    // the cheek. The pupil sits slightly towards the bridge of the nose.
    auto almond=[&](float u,float v){
        float a=T*u;
        float d=powf(std::max(.0f,1-v*v),.81f);
        return V{w*cosf(a)*v,h*sinf(a)*v*(1.f-.402f*std::abs(cosf(a))),.028f*d+.002f*v};
    };
    patch(32,9,almond,Soot,1,-1,true);
    V inner{-.084f*s*w,-.046f*h,.013};
    orb(inner,{w*.684f,h*.893f,.021},iris,24,1);
    orb(inner+V{-.092f*w*s,.109f*h,.016},{w*(slit?.233f:.348f),h*.754f,.012},Soot,20,.47);
    // The two highlights are actual convex lenses and follow the eyelids.
    orb(inner+V{-.157f*s*w,h*.393f,.030f},{w*.155f,w*.16f,.005f},Glaze,12);
    orb(inner+V{.368f*s*w,-.411f*h,.024f},{w*.064f,w*.078f,.003f},Glaze,10,.77);
    tuft(V{s*w*.37f,h*.294f,.001f},V{s*w*1.48f,h*.694f,-.024f},h*.237f,.008,Soot);
}
inline void ear(float s,bool cat,bool hare){
    const V root{s*.132f,.12f,-.024f};
    Scope ear(move(root)*turn(Z,-s*(hare?.258f:cat?.239f:.321f))*turn(X,hare?-.279f:-.133f),s<0?EarL:EarR);
    const float height=hare?.514f:cat?.216f:.268f,width=hare?.068f:cat?.105f:.114f;
    const int fur=cat?(s<0?Soot:Tangerine):hare?Fawn:Arctic;
    auto profile=[&](float v){
        return width*(hare?.29f+.711f*sinf(2.926f*v):1.f-.837f*v)*(1-ease(.909,1,v)*.921f);
    };
    auto arc=[&](float u,float v,float front){
        const float w=profile(v),x=u*w;
        const float rise=(1.f-u*u);
        float z=w*(front>0?.59f*std::abs(u)-.012f:-.683f*rise)+.015f*sinf(4.7f*v);
        return V{x,height*v,z};
    };
    for(int j=0;j<14;j++){
        const float v=j/14.f,b=(j+1)/14.f;
        const int end=hare&&j>=11?Soot:fur;
        for(int k=0;k<8;k++){
            float u=k*.25f-1,a=u+.25f;
            for(float sign:signs){
                const bool pink=sign>0&&std::abs(u+.125)<.745&&j>1&&j<(hare?11:13);
                auto A=arc(u,v,sign),B=arc(u,b,sign),C=arc(a,b,sign),D=arc(a,v,sign);
                int tint=pink?(j<6?EarRose:Blush):end;
                ribbon(A,B,C,D,tint,.918+.19*std::abs(u));
            }
            if(k==0||k==7){
                auto t=k?1.f:-1.f;
                ribbon(arc(t,v,-1),arc(t,b,-1),arc(t,b,1),arc(t,v,1),end);
            }
        }
    }
    for(int k=0;k<6;k++){
        V o=X*(k-2.5f)*.017+Z*.011;
        tuft(o+Y*.006,o+Y*(.064+.047*(k%3==0))-X*(k-2.5)*.008+Z*.02,.018,.014,k%3?Alabaster:Arctic);
    }
}
inline void face(bool cat,bool hare){
    int upper=hare?Fawn:cat?Tangerine:Arctic;
    Scope skull(move(head),Head);
    const float width=hare?.194f:.232f;
    patch(38,23,[&](float u,float v){
        float a=T*u,b=(v-.5f)*3.139f;
        float c=powf(cosf(b),.908f),q=sinf(b);
        float cheeks=1.f+.096f*bell((q+.189f)*4.f)-.223f*ease(.171f,.974f,-q);
        return V{width*c*sinf(a)*cheeks,.204f*q+.015f,.195f*c*cosf(a)-.012f-.024f*q};
    },upper,.949,1,true);
    for(float s:signs){
        const int mask=cat?(s>0?Tangerine:Soot):upper;
        if(cat&&s<0){
            orb({-.106,.073,.033},{.123,.146,.154},mask,22);
            tuft({-.083,.158,.089},{.019,.222,-.052},.084,.056,mask);
        }
        if(!hare){
            for(int i=0;i<6;i++){
                const float f=i/5.f;
                V q{.082f*s,.099f-.171f*f,.088f};
                V tip{(.217f+.062f*sinf(2.46f*f))*s,.158f-.242f*f,.046f-.179f*f};
                tuft(q,tip,.083,.066,i<3?mask:Alabaster,.896f+.109f*(i%2));
            }
        }else{
            tuft({s*.031f,.141f,.064f},{s*.121f,.245f,-.037f},.053,.047,Tangerine);
            tuft({s*.029f,.16f,.077f},{s*.063f,.268f,-.054f},.043,.062,Fawn);
            tuft({s*.079f,-.038,-.011},{s*.228f,-.1f,-.13f},.061,.071,Alabaster);
        }
        V cheek{s*.092f,-.076f,.077f};
        egg(cheek+V{-.117f*s,-.02f,.11f},cheek+V{s*(hare?.078f:.137f),.013f,-.069f},.086,.057,Alabaster,22);
        float yaw=hare?.809f:cat?.529f:.476f;
        V eye{(hare? .126f:.111f)*s,.024f,hare?.14f:.165f};
        if(cat&&s<0)eye.z+=.022f;
        const int iris=cat?Jasper:Iris;
        eyes(eye,s,yaw,cat?.067f:hare?.048f:.064f,cat?.056f:.044f,iris,cat);
        auto brow=eye+Y*.063-Z*.017;
        egg(brow-X*s*.039+Z*.025,brow+X*.059*s+Y*.021-Z*.048,.013,.014,cat?Fawn:Alabaster,14);
        ear(s,cat,hare);
    }
    // Tapered muzzle and lower jaw. Two tiny crescents meet at the lip.
    float reach=cat?.241f:hare?.26f:.306f;
    patch(28,16,[&](float u,float v){
        auto a=T*u;
        float d=1.f-v;
        float rad=.026f+.104f*d*d;
        float height=.029f+.079f*d*d;
        float z=reach-.176f*d;
        return V{cosf(a)*rad,-.026f-.021f*v+sinf(a)*height,z};
    },Alabaster,.979,1,true);
    for(float s:signs){
        V o{.029f*s,-.069f,reach-.038f};
        orb(o,{.054,.042,.042},Alabaster,14);
        V a=Z*(reach+.005)-Y*.083;
        cord(a,a+X*s*.027-Y*.014,a+X*s*.061-Z*.008,a+X*s*.071+Y*.006-Z*.028,.0027,Soot,15,6);
        if(cat||hare)for(int j=0;j<3;j++){
            V base{o.x+s*.042f,o.y-.008f+j*.013f,o.z+.031f};
            V tip=base+X*s*(.148f+.034f*j)+Y*(j-1)*.041-Z*.058;
            rod(base,tip,.0039,Alabaster,5,.96,.0013);
        }
    }
    orb({0,-.115f,reach-.062f},{.079,.037,.054},Alabaster,16,.9);
    orb({0,-.055f,reach+.008f},{.032,.023,.023},cat||hare?Russet:Soot,14,.784);
    tuft({0,-.061f,reach+.014f},{0,-.086f,reach+.009f},.022,.011,cat||hare?Russet:Soot);
}
inline void shawl(){
    const V center{0,.592,.303};
    // The scarf terminates in a point just below the lunar clasp.
    auto pointAt=[&](float u,float v){
        float a=u*T;
        float z=cosf(a),tip=powf(std::max(0.f,z),11.f);
        return center+V{sinf(a)*(.177f+.048f*v),.062f-v*(.093f+.141f*tip),z*(.178f+.053f*v)-v*.014f};
    };
    patch(48,7,pointAt,Turquoise,.873,1,true);
    for(float f:{.071f,.89f}){
        strand(48,5,[&](float t){return pointAt(t,f)+az(t*T)*.005;},[](float){return .0046;},Brass);
    }
    for(int i=0;i<24;i++){
        auto pos=[&](float u,float v){return pointAt(u,v)+az(T*u)*.009;};
        float k=(i+.5f)/24;
        ribbon(pos(k-.011,.55),pos(k,.364),pos(k+.011,.55),pos(k,.801),i%3?Weave:Glaze,.875);
    }
    Scope badge(move(center+V{.0,-.043,.232}));
    for(int i=0;i<22;i++){
        auto a=[&](float u){return radial(.68f+u*(T-1.36f))*.056;};
        auto b=[&](float u){return a(u)*(.958f-.442f*sinf(u*Pi))+Z*.01;};
        float u=i/22.f,v=(i+1)/22.f;
        ribbon(a(u),a(v),b(v),b(u),Brass,1.146);
        ribbon(a(u),a(u)-Z*.012,a(v)-Z*.012,a(v),Brass,.94);
    }
    ball({.039,.011,.004},.011,Honey,9);
}
inline void collar(){
    V c{0,.604,.327};
    disc(c,Y,.194,.072,Turquoise,24);
    for(float s:signs)torus(c+Y*s*.037,Y,.194,.006,Brass,24,5);
    Scope bell({},Throat);
    V p{0,.485,.519};
    torus(p+Y*.068,Z,.025,.009,Brass,9,5);
    orb(p,{.062,.061,.061},Brass,16);
    rim(p,Y,.062,.006,.013,Honey,16);
    disc(p+Z*.059,Z,.014,.012,Soot,10);
    rod(p+Z*.056,p+Z*.041-Y*.051,.006,Soot,5);
}
inline void mammalBody(bool cat,bool hare){
    const int pelt=cat?CalicoHide:hare?Fawn:Arctic;
    // Narrow waist between the shoulder and hip. Haunches are carried by
    // the rear legs. The chest and belly below are separate lighter patches.
    patch(32,30,[&](float u,float v){
        float t=T*u,z=(v-.5f)*.911f;
        float muscle=.049f*bell((z-.219f)*7)+.06f*bell((z+.24f)*7);
        float r=(.144f+muscle)*powf(std::max(.00001f,sinf(v*Pi)),.357f);
        return V{sinf(t)*r,.462f+cosf(t)*r*1.103f+.032f*sinf(5*v),z};
    },pelt,1,1,true);
    egg({0,.386,.063},{0,.743,.355},.177,.178,pelt,24);
    egg({0,.247,.262},{0,.688,.411},.148,.139,Alabaster,22);
    egg({0,.362,-.315},{0,.389,.323},.13,.117,Alabaster,18);
    if(!cat&&!hare){
        for(int i=0;i<19;i++){
            auto v=az((i-9)*.143f);
            V base=V{0,.594,.237}+v*.113;
            V tip=V{0,.409,.197}+v*.251+Y*(.029*cosf(i*2.561f));
            tuft(base,tip,.054,.063,i%4?Alabaster:Arctic,1.04);
        }
        shawl();
    }
    if(cat)collar();
    for(int k=0;k<4;k++){
        float s=k%2?1.f:-1.f;
        const bool front=k<2;
        V shoulder{s*.123f,.49f,front?.243f:-.228f};
        V elbow{s*.134f,.268f,front?.191f:-.203f};
        V ankle{s*.133f,.109f,front?.263f:-.327f};
        V toe{s*.134f,.056f,front?.297f:-.247f};
        {
            Scope upper({},Shoulder+k);
            float r=front?(hare?.067f:.079f):hare?.122f:.107f;
            V top=shoulder+Y*.099;
            if(!front)top+=Y*.041;
            egg(top,elbow-Y*.067+Z*(front?0:.047),r,r*(front?1.17f:1.567f),pelt,18,.951,X);
            egg(shoulder+Y*.078,elbow-Y*.053,r*.847,r*.871,pelt,14,.91);
            ball(elbow,front?.063:.077,front&&cat?Tangerine:pelt,13);
        }
        {
            Scope lower({},Elbow+k);
            rod(elbow,ankle,.052,cat?(k%2?Soot:Tangerine):hare?Fawn:SilverFur,12,.946,.041);
            ball(ankle,.044,cat||hare?Alabaster:Soot,10,.958);
            rod(ankle+Y*.051,ankle-Y*.025,.044,cat||hare?Alabaster:Carob,12,.811);
        }
        {
            Scope pad({},Paw+k);
            int trim=cat||hare?Alabaster:Carob;
            V end=toe+Z*(!front&&hare?.137:.051);
            egg(ankle-Z*.042,end-Y*.013,.049,.048,trim,14,.817);
            orb(toe,{.062,.054f,!front&&hare?.136f:.09f},trim,13,.894);
            for(int j=-1;j<=1;j++){
                V a=end+X*(j*.03)+Z*(.009-.007*std::abs(j))-Y*.019;
                orb(a,{.024,.027,.027},trim,9,.922);
            }
        }
    }
    Scope brush({},Tail);
    if(hare){
        orb({0,.529,-.448},{.133,.126,.135},Alabaster,16);
        for(int i=0;i<10;i++)tuft(croup,croup+az(i*T/10)*.111+V{0,.091,-.263},.067,.062,Alabaster);
    }else if(cat){
        auto q=[](float u){
            // Rise from the spine and curl over without folding back
            // through the head. Equal-distance bands are painted below.
            if(u<.621f)return cubic(V{0,.486,-.312},V{-.023,.557,-.792},V{.031,.814,-.766},V{.068,.987,-.675},u/.621f);
            return cubic(V{.068,.987,-.675},V{.118,1.22,-.557},V{.081,1.263,-.312},V{-.004,1.153,-.364},(u-.621f)/.379f);
        };
        strand(58,16,q,[](float s){return .051f-.018f*ease(.73,1,s);},CatTail,1,X);
        ball(q(1),.042,Alabaster,12);
    }else{
        auto curve=[](float u){
            return cubic(V{0,.477,-.292},V{.018,.164,-1.239},V{-.254,1.31,-1.17},V{-.196,1.017,-.40},u);
        };
        // Successive clumps of fur overlap like curved ribbons. The tuft
        // ends are pulled in the tangent direction of this same spine.
        auto fur=[&](float t,float a,float depth){
            V direction=norm(curve(t+.006)-curve(t-.006));
            V width=norm(cross(X,direction)),other=cross(direction,width);
            float r=.213f*powf(std::max(.00001f,sinf(t*Pi)),.791f)+.021f*(1-t);
            return curve(t)+(width*sinf(a)+other*cosf(a))*(r*depth);
        };
        patch(20,20,[&](float u,float v){return fur(v,u*T,.967f);},Arctic,1.02,1,true);
        for(int level=0;level<6;level++){
            int stripes=10+(level%2);
            float start=.013f+level*.121f;
            for(int j=0;j<stripes;j++){
                float angle=(j+.539f*level)*T/stripes;
                float depth=.307f+.042f*sinf(5.31f*level+.941f*j);
                int mat=level>=5||((level+j)%7==2&&level>3)?Alabaster:Arctic;
                float val=.891f+.153f*(.5f+.5f*cosf(2.416f*j+level));
                auto curl=[&](float u,float v){
                    float k=u*2.f-1.f;
                    float at=std::min(.998f,start+depth*(v-.136f*v*k*k));
                    float fan=(1.f-.643f*v*v)*k*.465f;
                    float profile=.832f+.372f*sinf(1.871f*v)-.164f*k*k;
                    return fur(at,angle+fan+v*.233f,profile);
                };
                patch(5,6,curl,mat,val);
                for(int k=0;k<5;k++){
                    float u=k/5.f,v=(k+1)/5.f;
                    V a=curl(u,1),b=curl(v,1);
                    const float far=std::min(.999f,start+depth+.056f);
                    V p=fur(far,angle+.341f,1.038f);
                    triFace(a,b,p,mat,val);
                    V q=fur(std::max(.02f,far-.113f),angle,.579f);
                    triFace(b,a,q,mat,val*.766);
                    triFace(p,b,q,mat,val*.931);
                }
            }
        }
    }
}
// Use the mesh's tint byte as a stable rest-space color mask. The three
// hard fur colors meet at iso-lines on the articulated skin.
inline void paintCalico(size_t from){
    for(size_t i=from;i<verts.size();i++){
        auto& vertex=verts[i];
        V p=vertex.p.xyz()*(1.f/32);
        if(int(vertex.p.w)==CalicoHide){
            float a=.109f*sinf(37*p.z+6*p.y)+.026f*cosf(p.x*48);
            float d=std::min({
                len(V{(p.x-.158f)*4.21f,(p.y-.469f)*5.33f,(p.z+.17f)*5.19f}),
                len(V{(p.x+.149f)*4.62f,(p.y-.594f)*5.97f,(p.z-.064f)*6.43f}),
                len(V{(p.x-.074f)*7.422f,(p.y-.64f)*4.16f,(p.z-.29f)*6.47f}),
                len(V{(p.x+.009f)*4.61f,(p.y-.567f)*4.71f,(p.z+.352f)*7.446f})});
            // Cream legs and belly, two orange flanks and four dark saddles.
            float light=.316f+.094f*cosf(2.91f*p.x+13.4f*p.z)-p.y;
            vertex.n.w=std::max(1.916f-std::min(1.044f,d+a),.433f+light*5.213f);
            if(light>-.056f)vertex.n.w=std::min(vertex.n.w,.397f-light*4.91f);
        }else if(int(vertex.p.w)==CatTail){
            vertex.n.w=std::clamp(2*(p.y-.444f)/.688f,.0f,1.99f);
        }
    }
}
inline void bird();
inline size_t first=0,count=0;
inline void keepsake(){
    Scope detail({},191);
    if(region==0){
        box(O,{.386,.247,.021},Alabaster);
        for(float s:signs){
            for(int i=-2;i<=2;i++){
                V a{.077f*i-.02f,.109f*s,.012f};
                V b=a+V{.029f,0,0},c=b+V{.02f,.013f*s,0};
                ribbon(a,b,c,c+a-b,i%2?Marine:Scarlet);
            }
        }
        triFace({-.184,.101,.013},{.184,.101,.013},{0,-.068,.034},Weave);
        disc({0,-.039,.038},Z,.046,.018,Scarlet,17);
        torus({0,-.039,.047},Z,.034,.007,Brass,17,4);
        for(int j=0;j<3;j++){
            V d=radial(j*Pi/3)*.021,c=V{0,-.039,.05};
            rod(c-d,c+d,.003,Alabaster,5);
        }
    }else if(region==1){
        for(int i=0;i<8;i++){
            V a=az(i*T/8);
            egg(a*.025-Y*.158,a*.217+Y*.036,.049,.069,i%2?Petal:Rose,14);
            egg(a*.021-Y*.117,a*.112+Y*.103,.061,.065,Alabaster,15);
        }
        orb(Y*.083,{.058,.084,.058},Ice,17);
        tuft(Y*.109,Y*.236,.042,.053,Ice);
        torus(Y*-.111,Y,.084,.013,Brass,20);
    }else if(region==2){
        orb(O,{.147,.145,.145},Brass,22);
        torus(-.041*Y,Y,.146,.011,Marine,28,7);
        rim(-.101*Y,Y,.131,.024,.057,Brass,24);
        torus(Y*.173,Z,.049,.016,Brass,17,6);
        ball(-.164*Y,.039,Carob,12);
        for(int k=0;k<8;k++){
            V a=az(k*T/8);
            disc(a*.139+Y*.054,a,.019,.011,Turquoise,10);
        }
    }else{
        for(int k=0;k<6;k++){
            Scope blade(turn(Z,k*T/6));
            V a{0,0,0},b{0,.234,.011},c{.148,.146,.041},d{.082,.165,-.051};
            triFace(a,b,c,k%2?Alabaster:WildGold);
            triFace(a,b,d,k%2?Scarlet:Brass);
            triFace(a,d,c,k%2?Poppy:WildGold,.88);
        }
        disc(O,Z,.046,.075,Brass,18);
        ball(Z*.041,.027,Turquoise,12);
    }
}
inline void make(){
    // Each packed unit is 1/4096 m here. Tiny eyelids and whiskers would
    // collapse at the terrain's 1/128 m precision.
    Scope skin({X*32,Y*32,Z*32,O},Coat);
    first=inds.size();
    auto begin=verts.size();
    if(region==1)bird();
    else{
        bool cat=region==2,hare=region==3;
        mammalBody(cat,hare);
        if(cat)paintCalico(begin);
        face(cat,hare);
    }
    count=inds.size()-first;
    for(size_t i=begin;i<verts.size();i++){
        int bone=int(verts[i].a.z);
        if(bone<Coat||bone>TipR)throw std::runtime_error("field guide joint outside assigned range");
    }
    keepsake();
}

// Rounded leading edge, shallow camber and a split tail for each flight feather.
inline void plume(V a,V b,float w,float thickness,int tint,float value,V front){
    V e=norm(b-a),side=norm(cross(front,e)),up=cross(e,side);
    auto contour=[&](float t,float f){
        float profile=powf(std::max(.0001f,sinf(Pi*t)),.658f)*(1.23f-.578f*t);
        return mixLinear(a,b,t)+side*(w*f*profile)+up*(.0094f*sinf(Pi*t)+thickness*(1-f*f)*profile);
    };
    for(int i=0;i<8;i++){
        auto v=i/8.f,y=v+.125f;
        float fade=1.f-.274f*v*v;
        ribbon(contour(v,-1),contour(y,-1),contour(y,0),contour(v,0),tint,value*fade);
        ribbon(contour(v,0),contour(y,0),contour(y,1),contour(v,1),tint,value*fade*.814f);
        ribbon(contour(v,-1),contour(v,1),contour(y,1),contour(y,-1),tint,value*.686f);
    }
}
inline void flight(float s){
    V base{.126f*s,.34f,-.017f};
    Scope upper(move(base),s<0?WingL:WingR);
    auto feather=[&](int i,float p,float x,float z,float u,float v,float width,int color){
        auto front=Y*.996+X*(s*.083);
        V a{s*x,p,z},b{s*u,p-.023f,v};
        float f=.931f+.115f*cosf(i*1.83f);
        plume(a,b,width,.013,color,f,front);
        if((i&1)==0)plume(a+Y*.012,mixLinear(a,b,.761f)+Y*.012,.0039,.002,KingBlue,1.296,front);
    };
    egg({s*-.071f,-.002,-.064},{s*.304f,0,-.03},.119,.028,Marine,20);
    for(int i=0;i<9;i++){
        float x=i*.027f;
        feather(i,-.016f+i*.002f,x,.032f,.079f+x*1.061f,-.298f-.064f*sinf(Pi*i/9),.05,i%3?Marine:KingBlue);
        feather(i,.017f,x,.046f,.058f+x*1.06f,-.207f+.023f*sinf(i),.047,KingBlue);
        feather(i,.032f,x,.071f,.052f+x,-.102f+.022f*sinf(i),.039,Turquoise);
    }
    Scope outer({},s<0?TipL:TipR);
    egg({s*.188f,-.01,-.01},{s*.584f,-.019,-.102},.074,.019,KingBlue,20);
    for(int i=0;i<12;i++){
        const float a=i/11.f;
        float x=.226f+.159f*a,tip=.299f+.447f*sinf(a*1.474f);
        float back=-.347f-.059f*sinf(a*Pi)+.238f*a*a;
        feather(i,.008f*a-.021f,x,-.012f,tip,back,.049,i%4?Marine:KingBlue);
        feather(i,.016f*a+.01f,x,.015f,.146f+.627f*tip,back*.621f,.043,KingBlue);
        feather(i,.026f+.013f*a,x-.042f,.029f,.171f+.459f*tip,back*.332f+.012f,.042,i%2?KingBlue:Turquoise);
    }
}
inline void bird(){
    int blue=KingBlue;
    egg({0,.191,-.303},{0,.403,.221},.168,.189,blue,26);
    egg({0,.162,-.188},{0,.378,.334},.166,.158,Tangerine,28,1.127);
    egg({0,.326,.082},{0,.42,.319},.114,.101,Alabaster,22);
    for(float s:signs){
        Scope leg({},Shoulder);
        V hip{.063f*s,.189f,-.052f},heel{.081f*s,.073f,-.068f},foot{.075f*s,.021f,.015f};
        egg(hip+Y*.043,heel,.043,.039,Tangerine,12);
        rod(heel,foot,.015,Russet,10,1,.011);
        ball(foot,.017,Russet,9);
        for(int k=-1;k<=2;k++){
            V nail=foot+V{k==2?0.f:k*.037f,-.011f,k==2?-.061f:.069f-.019f*std::abs(k)};
            cord(foot,foot+Y*.019,nail+Y*.011,nail,.007,Tangerine,8,6);
            rod(nail,nail+norm(nail-foot)*.012-Y*.004,.007,Soot,8,1,.001);
        }
    }
    for(float s:signs)flight(s);
    {
        Scope fan({},Feathers);
        for(int i=-4;i<=4;i++){
            float depth=std::abs(i)*.014f;
            V a{.008f*i,.267f,-.16f},b{.029f*i,.154f-depth,-.556f+depth};
            plume(a,b,.042,.012,i%2?Marine:KingBlue,1.09,Y);
        }
        for(int i=-3;i<=3;i++){
            auto t=i*.37f;
            plume({.032f*i,.438f,.03},{.148f*sinf(t),.221f+.018f*cosf(t),-.392f},
                  .043,.018,KingBlue,1.27,Y*cosf(t)+X*sinf(t));
        }
    }
    Scope skull(move({0,.489,.187}),Head);
    orb({0,-.006,-.021},{.179,.144,.186},blue,28);
    orb({0,-.074,.012},{.151,.098,.166},Alabaster,24);
    for(float s:signs){
        egg({s*.109f,-.036f,.123},{s*.127f,-.093f,-.176f},.072,.055,Tangerine,16,1.241);
        tuft({s*.112f,-.017f,.139},{s*.171f,-.108f,-.179f},.056,.053,Tangerine,1.17);
        tuft({s*.088f,-.003f,.09},{s*.134f,-.094f,-.237f},.073,.061,Alabaster);
        tuft({s*.064f,.012f,.168},{s*.207f,.013f,-.143f},.068,.049,Marine);
        eyes({s*.122f,.018f,.094f},s,.971f,.041,.032,Iris);
        for(int k=0;k<5;k++){
            auto tone=k%3==0?Turquoise:KingBlue;
            float v=k*.016f;
            plume({s*(.066f+v),.045f,.144f-v},{s*(.128f+v),.123f-.031f*k,-.139f-.017f*k},
                  .051,.021,tone,1.133,Y*.811+X*s*.54);
        }
    }
    for(int i=-4;i<=4;i++){
        float u=i/4.f;
        V root{.029f*i,.044f,.15f-.067f*u*u};
        V tip{.141f*u,.145f-.121f*u*u,-.236f+.084f*u*u};
        plume(root,tip,.036,.032,blue,1.12,Y*.93f+X*u*.55);
        for(int k=0;k<4;k++){
            float t=.204f+.155f*k;
            auto p=mixLinear(root,tip,t)+Y*(sinf(Pi*t)*(.038f-.015f*u*u))+.009f*X*u;
            egg(p,p+V{.005f*u,-.002f,-.031f},.009,.007,k%2?Ice:Turquoise,8,1.17f);
        }
    }
    // Long two-part bill. Fine seam and lighter lower mandible.
    for(float s:signs){
        auto edge=[&](float v,float x){
            float h=powf(1.002f-v,.93f);
            return V{.063f*x*h,-.023f-.061f*v+h*(s*(.043f-.027f*std::abs(x))-.004f),.103f+.418f*v};
        };
        for(int i=0;i<14;i++){
            float a=i/14.f,b=(i+1)/14.f;
            for(float side:signs){
                ribbon(edge(a,0),edge(b,0),edge(b,side),edge(a,side),s>0?Soot:Carob);
                ribbon(edge(a,side),edge(b,side),edge(b,side)-Y*s*.017f*(1-b),edge(a,side)-Y*s*.017f*(1-a),s>0?Marine:Russet,.874);
            }
        }
    }
}
}
