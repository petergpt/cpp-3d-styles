#pragma once
#include "geometry.h"
// Single-line shop alphabet, in a 14 by 14 signwriter's square. Origin at upper left.
inline const char *letter(char c){
    switch(c){
        case 'A':return "0E70EE 3BDB";
        case 'B':return "0E00A0D2D5B787 07B7E9ECE D"; // shortened below
        case 'C':return "E3B030031B3EBEED";
        case 'D':return "0E0090D2E4EADC9E0E";
        case 'E':return "E0000EEE 07C7";
        case 'F':return "E0000E 07C7";
        case 'G':return "E3C03012040A1C3EBEEC ECE878";
        case 'H':return "000E E0EE 07E7";
        case 'I':return "10D0 707E 1EDE";
        case 'J':return "E0EBCE3E0B 50E0";
        case 'K':return "000E E0C14809 67EE";
        case 'L':return "000EEE";
        case 'M':return "0E0079E0EE";
        case 'N':return "0E00EEE0";
        case 'O':return "30B0D1E3EBDDBE3E1D0B031130";
        case 'P':return "0E00B0D1E3E5D7B808";
        case 'Q':return "30B0E3EBCD9E3E0B0330 89EE";
        case 'R':return "0E00B0D1E3E5D7B808 78EE";
        case 'S':return "E2B0301103153767B7D8EAECCE2E0C";
        case 'T':return "00E0 707E";
        case 'U':return "000B3EBEEBE0";
        case 'V':return "007EE0";
        case 'W':return "003E769ECEE0";
        case 'X':return "00EE 0EE0";
        case 'Y':return "00777E E077";
        case 'Z':return "00E00EEE";
        case '0':return "40A0D2E4EADC AE4E2C1A142240";
        case '1':return "03808E 2EDE";
        case '2':return "031130B0D1E3E5C7A84A0D0EEE";
        case '3':return "00D066B7D8EAECCE4E1D0B";
        case '4':return "B0BA0AB0 B0BE 0AEA";
        case '5':return "D02016A6D7E9EBCD9E3E1D";
        case '6':return "D2B05023151B3EBEDEEBE9C7A626";
        case '7':return "00E04E";
        case '8':return "37B7E5E2B0300205370A0C3EBEECEA B7";
        case '9':return "1C3EBEDD EB E4D2A0300205 0527C7";
        case '-':return "17D7";
        case '.':return "6D8D";
        default:return "";
    }
}
enum Han{SEA,STAR,TRAVEL,SHOP,SELF,HELP,WASH,COAT,OPEN,GREAT,WING,SOUTH,PHARM,MOON,FLOWER,FAT,NIGHT};
inline const char* han(Han k){
    switch(k){
        case SEA:return "1032 0527 0E39 705434 52E2 465D 66D6CF AE 4888 498A 38E8 4CEC 8586 9A AA";
        case STAR:return "2025C5C020 22C2 371A0B 38D8 3BCB 767E 0EEE";
        case TRAVEL:return "2032 0363 2366090D 26564D3E2D 907344 73E3 C48768 878EAE D697 97BCCEED";
        case SHOP:return "6072 0D1932E2 8489 86D6 496A4DCDCA4A";
        case SELF:return "7042 222DCDC222 25C5 29C9 2DCD 2D2E CDCE";
        case HELP:return "1D111 1151515C 1454 1858 0C6B 73E3DCCD BEAE 909A6D5E";
        case WASH:return "1032 0527 0E39 7146 64D4 9198 4898E8 787A6C4E A8ACCEDFEEEB";
        case COAT:return "6072 03E3 738735 7769680B 696E9B 76ACDEED D687";
        case OPEN:return "0E004405 01  15 00 11515515 1353 9195D5D191 93D3 D1DDCE 37B7 2ACA 575A4D 919D";
        case GREAT:return "04E4 7175430D 75A9CEEE";
        case WING:return "403176 3686583C0E 0353 718D6E 8687AADE D678";
        case SOUTH:return "04E4 7076 2616 16 161E 16D6DEBE 4789 A789 3ACA 3CDC 797E";
        case PHARM:return "1044 406257 133616 780E 04E4 38D8 707E 0AEB 7A2E 7ACE";
        case MOON:return "0E2A20C0CEAE 24C4 28C8";
        case FLOWER:return "03E3 4146 A1A6 6758390B 484D 858DBEEEED D788";
        case FAT:return "023212 118786 31A144 4AE6 1C5B 70216D 0CCC 849E 298A";
        case NIGHT:return "6172 12E2 63280A 483E 938675 85D5BA8C6E A7ACEE";
    }
    return "";
}
// The four neon characters and fascia are set out separately from small painted copy.
inline const char *mainHan(Han k){
    switch(k){
        case SEA:return "1022 0527 0E29 7145 63E3 66C6BBAC9E7E 665C 38E8 4CDC 8687 899A";
        case STAR:return "2126C6C121 23C3 471A0B 38D8 3BCB 777E 0EEE";
        case TRAVEL:return "2032 0363 23291C0E 26564D3E2D 917344 73E3 D478 878E9D E6B8 98ACDE";
        case SHOP:return "6072 0E1B1222E2 7379 76D6 494DCDC949";
        case SELF:return "7042 222DCDC222 25C5 29C9 2D2E CDCE";
        case HELP:return "1D11515B 1454 1858 0D6B 63D3DACEAE 90975B4D";
        case WASH:return "1022 0426 0E29 7146 64D4 9198 38E8 686B5D3E A8ADCEDDEB";
        case COAT:return "6072 13D3 7357280A 585E9C 769ABCCE C687";
        default:return han(k);
    }
}
template<class P>inline void drawpath(P fn,const char*str,V origin,V u,V v){
    V p;bool have=false;
    for(int i=0;str[i];){
        if(str[i]==' '){have=false;i++;continue;}
        if(!str[i+1]||str[i+1]==' '){i++;continue;}
        auto val=[](char a){return (a>='A'?a-55:a-48)*(1/14.f);};
        V q=origin+u*val(str[i])+v*val(str[i+1]);i+=2;
        if(have&&len(q-p)>.000001)fn(p,q);
        p=q;have=true;
    }
}
inline void paint(Set&s,const char *str,V o,V w,V h,float width,M m){
    V n=unit(cross(h,w));
    drawpath([&](V a,V b){V d=unit(b-a)*(.47f*width),v=unit(cross(n,b-a))*(width*.50f);
        s.quad(a-d+v,a-d-v,b+d-v,b+d+v,m);},str,o,w,h);
}
inline void text3(Set&s,string str,V o,V w,V h,float width,M m,float space=.38f){
    if(!str.size())return;
    V a=w/(str.size()+(str.size()-1)*space);
    for(char c:str){paint(s,letter(c),o,a,h,width,m);o+=a*(1+space);}
}
inline void neon(Set&s,const char *str,V o,V w,V h,float r,V color){
    V n=unit(cross(h,w));
    drawpath([&](V a,V b){
        V d=unit(b-a)*(.55f*r);
        s.line(a-n*.044,b-n*.044,r*1.90,tar,5);
        s.line(a-d,b+d,r,M(color,GLOW),7);
    },str,o,w,h);
}
