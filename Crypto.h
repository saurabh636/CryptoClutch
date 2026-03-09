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

#ifndef CRYPTO_API_H
#define CRYPTO_API_H

#include <iomanip>
#include <bitset>
#include <vector>

namespace Crypto
{
unsigned uint32(unsigned x);
unsigned byteReverse(unsigned x);

inline unsigned long rotL32(unsigned long n, unsigned int c);

template <typename T, int N>
inline T rotLN(T const& val, unsigned int cnt);

inline unsigned long rotL32(unsigned long n, unsigned int c);

template <typename T, int N>
inline T rotRN(T const& val, unsigned int cnt);

inline unsigned long rotR32(unsigned long n, unsigned int c);

template<std::size_t N>
bool operator<(std::bitset<N> const& x, std::bitset<N> const& y);

std::bitset<256> hashToBitset(std::string const &hashHex);

template <typename T>
std::string toHexString (T const& val);

template<std::size_t M, std::size_t N>
std::bitset<N> bitSubset(std::bitset<M> const& ib, unsigned int R, unsigned int L);

template<int N>
std::bitset<N> strToBitset(std::string const& str);

std::string a2b_hex(std::string const& hexstr);
std::string b2a_hex(std::string const& str);

std::string sha256(std::string const& msg);

std::string dblSha256(std::string const& msg);

std::string getmerkleroot(std::vector<std::string> const& txdata);

}
#endif
