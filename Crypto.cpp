/*
 * Author: Saurabh Srivastava (saurabh636@gmail.com)
 * 
 * MIT License
 *
 * Copyright (c) 2026 Saurabh Srivastava
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include  "Crypto.h"

#include <iostream>
#include <iomanip>
#include <cmath>
#include <bitset>
#include <vector>
#include <set>
#include <sstream>
#include <array>

namespace Crypto {
    
unsigned uint32(unsigned x)
{
    return (x & 0xffffffffL);
}


unsigned byteReverse(unsigned x)
{
    return uint32(( (x << 24) | ((x << 8) & 0x00ff0000) |
                    ((x >> 8) & 0x0000ff00) | (x >> 24) ));
}


/*inline unsigned long rotL32(unsigned long n, unsigned int c)
{
  const unsigned int mask = (CHAR_BIT*sizeof(n) - 1);  // assumes width is a power of 2.

  // assert ( (c<=mask) &&"rotate by type width or more");
  c &= mask;
  return (n<<c) | (n>>( (-c)&mask ));
}*/


template <typename T, int N>
inline T rotLN(T const& val, unsigned int cnt)
{
  T v{val};
  
  for (unsigned i=0; i < cnt; ++i)
  {
    T temp = v & 0x80000000;
    v <<= 1;  // shift left
    v |= (temp >> (N-1)); // put the previous high bit in the low bit
  }
  return v;
}


inline unsigned long rotL32(unsigned long n, unsigned int c)
{
  return rotLN<unsigned long, 32>(n, c);
}


template <typename T, int N>
inline T rotRN(T const& val, unsigned int cnt)
{
  T v{val};
  
  for (unsigned i=0; i < cnt; ++i)
  {
    T temp = v & 1;  // extract the low bit
    v >>= 1;  // shift right
    v |= (temp << (N-1)); // put the previous low bit in the high bit
  }
  return v;
}


inline unsigned long rotR32(unsigned long n, unsigned int c)
{
  return rotRN<unsigned long, 32>(n, c);
}


template<std::size_t N>
bool operator < (std::bitset<N> const& x, std::bitset<N> const& y)
{
    for (int i = N-1; i >= 0; --i) 
    {
        if (x[i] ^ y[i]) return y[i];
    }
    return false;
}


template<>
bool operator < <256>(std::bitset<256> const& x, std::bitset<256> const& y)
{
    for (int i = 255; i >= 0; --i) 
    {
        if (x[i] ^ y[i]) return y[i];
    }
    return false;
}


std::bitset<256> hashToBitset(std::string const &hashHex)
{
    // hash should NOT start with "0x"..
    std::bitset<256> bits{0};
    unsigned pos{0};

	for (int i = hashHex.length()-1; i >= 0; --i)
	{
		switch (hashHex[i])
		{
			case '0': break;
			case '1': bits.set(pos+3); break;
            
			case '2': bits.set(pos+2); break;
            
			case '3': bits.set(pos+3); 
                      bits.set(pos+2); break;
                      
			case '4': bits.set(pos+1); break;
            
			case '5': bits.set(pos+1); 
                      bits.set(pos+3); break;
                      
			case '6': bits.set(pos+1); 
                      bits.set(pos+2); break;
                      
			case '7': bits.set(pos+1); 
                      bits.set(pos+2); 
                      bits.set(pos+3); break;
                      
			case '8': bits.set(pos+0); break;
            
			case '9': bits.set(pos+0); 
                      bits.set(pos+3); break;
                      
			case 'a': bits.set(pos+0); 
                      bits.set(pos+2); break;
                      
			case 'b': bits.set(pos+0); 
                      bits.set(pos+2);
                      bits.set(pos+3); break;
                      
			case 'c': bits.set(pos+0); 
                      bits.set(pos+1); break;
                      
			case 'd': bits.set(pos+0); 
                      bits.set(pos+1);
                      bits.set(pos+3); break;
                      
			case 'e': bits.set(pos+0); 
                      bits.set(pos+1);
                      bits.set(pos+2); break;
                      
			case 'f': bits.set(pos+0); 
                      bits.set(pos+1);
                      bits.set(pos+2);
                      bits.set(pos+3); break;
                      
            default : std::cout<<"Invalid character " << hashHex[i] << " in hash string." << std::endl; break;
		}
        
        pos += 4;
	}
   
	return bits;
}


template <typename T>
std::string toHexString (T const& val)
{
    std::stringstream sstream;
    sstream << std::setfill ('0') << std::setw (8);
    sstream << std::hex << val;
    return sstream.str();
}


template<std::size_t M, std::size_t N>
std::bitset<N> bitSubset(std::bitset<M> const& ib, unsigned int R, unsigned int len)
{
    //std::cout << " ib= " << ib << std::endl;
    //ib << (M-L-1);
    //ib >> (M-N);
    //std::cout << " ib= " << ib << std::endl;
    
    std::bitset<N> subset{0ul};
    unsigned count{0};
    for (unsigned i=R; i < R+len; ++i)
    {
        subset.set(count, ib[i]);
        ++count;
    }
    
    //std::cout << subset << std::endl;
    return subset;
}


template<int N>
std::bitset<N> strToBitset(std::string const& str)
{
    std::string bitStr{""};
    unsigned size{0};
    for (auto const& ch : str)
    {
        bitStr += std::bitset<8>(ch).to_string();
        size += 8;
    }
  
    return  (std::bitset<N>(bitStr) << (N - size)) ;
}


std::string hexBits(char const& hexCh)
{
    std::string sReturn{""};
    switch (hexCh)
	{
		case '0': sReturn.append ("0000"); break;
		case '1': sReturn.append ("0001"); break;
		case '2': sReturn.append ("0010"); break;
		case '3': sReturn.append ("0011"); break;
		case '4': sReturn.append ("0100"); break;
		case '5': sReturn.append ("0101"); break;
		case '6': sReturn.append ("0110"); break;
		case '7': sReturn.append ("0111"); break;
		case '8': sReturn.append ("1000"); break;
		case '9': sReturn.append ("1001"); break;
		case 'a': sReturn.append ("1010"); break;
		case 'b': sReturn.append ("1011"); break;
		case 'c': sReturn.append ("1100"); break;
		case 'd': sReturn.append ("1101"); break;
		case 'e': sReturn.append ("1110"); break;
		case 'f': sReturn.append ("1111"); break;
                      
        default : std::cout<<"Invalid hex character: " << hexCh << std::endl; break;
	}
    return sReturn;
}


char hexChars[] = {'0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f'};
std::string a2b_hex(std::string const& hexstr)
{
    if (hexstr.size() % 2 != 0) return "ERROR IN CONVERSION!!";
  
    std::set<unsigned char> hexChs(hexChars, hexChars+16);
    
    std::string str{""};
    for (unsigned i = 0; i < hexstr.size(); i+=2)
	{
        str += static_cast<unsigned char>(std::bitset<8>(hexBits(hexstr[i]) + hexBits(hexstr[i+1])).to_ulong());
    }
    
    return str;
}


std::string b2a_hex(std::string const& str)
{
    std::string strHex{""};
    for (auto&& ch : str)
	{
        std::string chBits{std::bitset<8>(static_cast<short>(ch)).to_string()};
        std::bitset<4> h0{chBits.substr(0, 4)};
        std::bitset<4> h1{chBits.substr(4, 4)};
        strHex += hexChars[h0.to_ulong()];
        strHex += hexChars[h1.to_ulong()];
    }
    return strHex;
}


std::string sha256(std::string const& msg)
{
    // Initialize array of round constants:
    // (first 32 bits of the fractional parts of the cube roots of the first 64 primes 2..311):
    constexpr std::array<unsigned long, 64> const K = {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
            0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
            0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
            0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
            0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
            0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
            0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
            0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
            };

    unsigned long h0 = 0x6a09e667;
    unsigned long h1 = 0xbb67ae85;
    unsigned long h2 = 0x3c6ef372;
    unsigned long h3 = 0xa54ff53a;
    unsigned long h4 = 0x510e527f;
    unsigned long h5 = 0x9b05688c;
    unsigned long h6 = 0x1f83d9ab;
    unsigned long h7 = 0x5be0cd19;
    
    //constexpr unsigned long const p32 {0xffffffff};
    
    unsigned int const nBlks{static_cast<unsigned int>(std::ceil(float(msg.size()*8 + 1 + 64) / float(512)))};
    
    std::bitset<64> const msgBitsSize{msg.size()*8};
    std::vector<std::bitset<512>> msgBitsets;
    msgBitsets.reserve(nBlks);
    
    unsigned int i{0}, size{0}, msgEndBlk;
    int pos{-1};
    while (i < nBlks)
    {
        pos = (i*64 > msg.size() ? -1 : i*64);
        size = (i*64+64 < msg.size() ? 64 : msg.size() - i*64);
        
        msgBitsets.push_back(std::move(strToBitset<512>((pos < 0 ? "" : msg.substr(pos, size)))));
     
        ++i;
        if (i == nBlks)
        {
            msgEndBlk = std::floor(float(msg.size()*8 + 1) / float(512));
            msgBitsets[msgEndBlk].set(511-(msg.size()*8 % 512), 1);
            
            // replace last block's last 64 with msg size ..
            for (int k=0; k < 64; ++k)
                msgBitsets[nBlks-1].set(k, msgBitsSize[k]);  
        }
    }
    
    for (auto const& bitSet : msgBitsets)
    {
        std::array<unsigned long, 64> w{0};
        unsigned long a, b, c, d, e, f, g, h, s0, s1, S0, S1, ch, temp1, temp2, maj;
        
        std::string const bitStr = bitSet.to_string();
        for (int i=0; i < 16; ++i)
        {
            w[i] = std::bitset<32>(bitStr.substr(i*32, 32)).to_ulong();
            //w[i] = bitSubset<512, 32>(bitSet, i*32, 32).to_ulong();
        }
        
        // Extend the first 16 words into the remaining 48 words w[16..63] of the message schedule array:
        for (int i=16; i < 64; ++i)
        {
            s0 = rotR32(w[i-15], 7) ^ rotR32(w[i-15], 18) ^ (w[i-15] >> 3);
            s1 = rotR32(w[i-2], 17) ^ rotR32(w[i-2], 19) ^ (w[i-2] >> 10);
            w[i] = (w[i-16] + s0 + w[i-7] + s1);
        }
        
        // Initialize working variables to current hash value:
        a = h0;
        b = h1;
        c = h2;
        d = h3;
        e = h4;
        f = h5;
        g = h6;
        h = h7;
        
        for (int i=0; i < 64; ++i)
        {
            S1 = rotR32(e, 6) ^ rotR32(e, 11) ^ rotR32(e, 25);
            ch = (e & f) ^ ((~e) & g);
            temp1 = (h + S1 + ch + K[i] + w[i]);
            S0 = rotR32(a, 2) ^ rotR32(a, 13) ^ rotR32(a, 22);
            maj = (a & b) ^ (a & c) ^ (b & c);
            temp2 = (S0 + maj);
 
            h = g;
            g = f;
            f = e;
            e = (d + temp1);
            d = c;
            c = b;
            b = a;
            a = (temp1 + temp2);
        }
        
        // Add the compressed chunk to the current hash value:
        h0 = (h0 + a);
        h1 = (h1 + b);
        h2 = (h2 + c);
        h3 = (h3 + d);
        h4 = (h4 + e);
        h5 = (h5 + f);
        h6 = (h6 + g);
        h7 = (h7 + h);
    }
    
    // Produce the final hash value (big-endian):
    //std::string digest {toHexString(h0) + toHexString(h1) + toHexString(h2) + toHexString(h3) +
      //                  toHexString(h4) + toHexString(h5) + toHexString(h6) + toHexString(h7)};
 
    return {toHexString(h0) + toHexString(h1) + toHexString(h2) + toHexString(h3) +
            toHexString(h4) + toHexString(h5) + toHexString(h6) + toHexString(h7)};
}


std::string dblSha256(std::string const& msg)
{
    return sha256(sha256(msg));
}


std::string getmerkleroot(std::vector<std::string> const& txdata)
{
    unsigned const txlen{static_cast<unsigned int>(txdata.size())};
    std::vector<std::string> roots;
    std::vector<std::string> dshatxdata;
    dshatxdata.resize(txlen);
    
    for (unsigned int i=0; i < txlen; ++i)
    {
       dshatxdata[i] = dblSha256(a2b_hex(txdata[i]));
    }
    
    if (txdata.size() % 2) dshatxdata.push_back(dshatxdata[txlen-1]);

    std::cout << "Computing merkle root.." << std::endl;
         
    while (dshatxdata.size() > 1)
    {
        roots.clear();
        for (unsigned int i=0; i < dshatxdata.size(); i+=2)
        {
            roots.push_back(dblSha256(dshatxdata[i] + (i+1 < dshatxdata.size() ? dshatxdata[i+1] : "") ));
        }
        std::swap(roots, dshatxdata);
    }
    
    return dshatxdata[0];
}

}