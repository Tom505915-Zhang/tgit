#include<iostream>
#include<cstdint>
#include<string>
#include<iomanip>
#include<sstream>
using namespace std;
struct hash256{
    
    uint32_t h0 =0x6a09e667,h1 =0xbb67ae85,h2=0x3c6ef372;
    uint32_t h3=0xa54ff53a,h4=0x510e527f,h5=0x9b05688c;
    uint32_t h6=0x1f83d9ab,h7=0x5be0cd19;
    const uint32_t K[64] = {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
        0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
        0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
        0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
        0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
        0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
        0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
        0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
        0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
        0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
        0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
        0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
        0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
        0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
        0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
        0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
    };
    string data;
    void padding(string raw){
        this->data=raw;uint64_t L=data.length()*8;
        data+=(char)0x80;
        while(data.length()%64!=56)data+='\0';
        for(int i=7;i>=0;i--)data+=char((L>>(i*8)))&0xff;
    } 
    uint32_t rort(int n,uint32_t x){return x>>n | (x<<(32-n));}
    uint32_t ch(uint32_t x,uint32_t y,uint32_t z){return (x&y)^(~x&z);}
    uint32_t maj(uint32_t x,uint32_t y,uint32_t z){return (x&y)^(x&z)^(y&z);}
    uint32_t bsigma0(uint32_t x){return rort(2,x)^rort(13,x)^rort(22,x);}
    uint32_t bsigma1(uint32_t x){return rort(6,x)^rort(11,x)^rort(25,x);}
    uint32_t sigma0(uint32_t x){return rort(7,x)^rort(18,x)^(x>>3);}
    uint32_t sigma1(uint32_t x){return rort(17,x)^rort(19,x)^(x>>10);}
    
    uint32_t W[64]={0};
    
    void comp(){
        uint32_t a=h0,b=h1,c=h2,d=h3,e=h4,f=h5,g=h6,h=h7;
        for(int i=0;i<64;i++){
            uint32_t t1=h+bsigma1(e)+ch(e,f,g)+K[i]+W[i];
        	uint32_t t2=bsigma0(a)+maj(a,b,c);
        	h=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;
        }
        h0+=a;h1+=b;h2+=c;h3+=d;h4+=e;h5+=f;h6+=g;h7+=h;
    }
    
    void Ex(){
       for(int i=0;i<data.length()/64;i++){
           for(int j=0;j<16;j++){
               W[j]=0;
               for(int f=0;f<4;f++){
       				W[j]|=uint32_t((unsigned char)data[i*64+j*4+f]) << ((3-f)*8);
               }
           }
           for(int j=16;j<64;j++){
               W[j]=sigma1(W[j-2])+W[j-7]+sigma0(W[j-15])+W[j-16];
           }
           comp();
       }
    }
    string result(){
        stringstream ss;
        uint32_t H[8]={h0,h1,h2,h3,h4,h5,h6,h7};
        ss<<hex<<setfill('0');
        for(int i=0;i<8;i++){
            ss<<setw(8)<<H[i];
        }
        return ss.str();
    }
};
string hash_m(string raw){
    hash256 hs; 
   	hs.padding(raw);
   	hs.Ex();
   	return hs.result();
} 
int main(){
    cout<<hash_m("abc");
}