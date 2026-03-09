/**
 * @file    main.cpp
 * @author  Saurabh Srivastava (saurabh636@gmail.com)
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

#include <iostream>
#include <fstream>
#include <map>
#include <time.h>
#include <cmath>

#include "bitcoinapi.h"
#include "Crypto.h"
#include "exception.h"

using namespace Crypto;

using ULL = unsigned long long int;

void updateNoncesFile(BitcoinAPI& btc);
void readNoncesFile(std::vector<ULL> &nonces);
void generateNewNonces(std::vector<ULL> const& nonces, 
                       std::vector<ULL>& newNonces, int op, int seed);

int main(int argc, char **argv)
{
    std::cout << "BTC mining client.." << std::endl;
    
    std::string const username {"uname"};
	std::string const password {"password"};
	std::string const host {"127.0.0.1"};
	int const port {8332};

	BitcoinAPI btc {username, password, host, port};
    
    std::vector<ULL> nonces;
    std::vector<ULL> newNonces;
    nonces.reserve(btc.getblockcount());
    
    std::cout << " a =    " << Crypto::sha256("a") << std::endl;
    std::cout << "answer: " << "ca978112ca1bbdcafac231b39a23dc4da786eff8147c4e72b9807785afee48bb" << std::endl;
    std::cout << " abc =    " << Crypto::sha256("abc") << std::endl;
    std::cout << "answer:   " << "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad" << std::endl;
    std::cout << " doublesha = " << Crypto::sha256("010000000115370dce521a2a4764fbabcf877fd15dff017b84bf9c37f71118a767661b4260010000006a4730440220077a842bd02c93fa90cd3b48dcf6347f615f926dc5cf48fa5d123dec8a4addcc02203a75c05d140064c9a08d20e32743b118dbacb026b5b073dfcbfce3f662461a6b012102c31e0d97c63fd63f8857c6aa615f30eb11b2fd564a6cf4c425d99ac9b149ff08ffffffff02bcfe7a01000000001976a91493797b81684549a1ddd2ff028c641ebd33ce0e2388ace0c197020000000017a9140fea69810517cdb9f63bb6990ea664a803f935528700000000") << std::endl;
    std::cout << "answer     : " << "ebe474edf2545d8506497f6463b7e2225bed160cb72b384cbbe2db76a71aa909" << std::endl;

    std::string const rawTxn{"0100000001e56d81561afecd9d421eb4175c4ec51eebf3c647761a684dc3d16175243e655f010000006b483045022100c8b867b72cafff8ad0a17f77edfe82e6aacdde288c55a0ae5b85e1262d444c2b02205916e2977ccfcdff334ec891a51705c72ca3e290665f364d1e30a43868293b09012102201fbe1602e42735a0224da8971b04ecc6f5d6c154355c949b614b659b3e6cd4ffffffff0200e1f505000000001976a9149b859d4a4dd04e71645c6fbea1c50365cec6bab088ac51abba20000000001976a914bdb0ba123be093bc8e68bc78a29a515d1d7152df88ac00000000"};
    decoderawtransaction_t const rtx = btc.decoderawtransaction(rawTxn);
    std::cout<< " Raw txn : " << rtx.txid << std::endl; 
    
    try
    {
        std::cout << "\nCurrent BTC Balance : " << btc.getbalance() << ", Block count: " << btc.getblockcount() 
                  << ", No. of connections: " << btc.getconnectioncount() << std::endl;
        
        updateNoncesFile(btc);
        readNoncesFile(nonces);
        
        newNonces.reserve(4*nonces.size());
        for (int i=0; i < 400000; i+=8123)
        {
            generateNewNonces(nonces, newNonces, 0, i);
            generateNewNonces(nonces, newNonces, 1, i);
            generateNewNonces(nonces, newNonces, 2, i);
        }
        //nonces.clear();
        
        std::cout << "Fetching block template.." << std::endl;
        blocktemplatedata_t btd = btc.getblocktemplate();
        
        //std::string const difficulty {"00000000000000000000"};
        //unsigned const numzeros {difficulty.size()};
        
        std::bitset<256> const targetBits {Crypto::hashToBitset(btd.target)};
        std::cout << "Block target: " << targetBits << std::endl;
        
        std::string hashval, headerWithNonce;
        unsigned id {0}, round{0};
        bool found {false};
        
        while (!found)
        {
            ++round;
            std::cout << "Assembling new block header.." << std::endl;
            std::string const header = btc.assembleheader(btd, nonces[round], round);
            id = 0;
            for (auto const& nonce : newNonces)
            {
                ++id;
                headerWithNonce = header + std::to_string(nonce);
                hashval = Crypto::dblSha256(headerWithNonce); 
           
                if (id % 100000 == 0)
                    std::cout << "Round: " << round << ", At nonce :" << id << " of "<< newNonces.size() << " nonces generated." << std::endl;
            
                if (Crypto::hashToBitset(hashval) < targetBits)
                {
                    std::cout << "Proof of work found!" << std::endl;
                    std::cout << "Block hash: " << hashval << std::endl;
                    std::cout << "Nonce: " << nonce << ", id : " << id << std::endl;
                    found = true;
                    break;
                }
            }
        
            if (!found)
                std::cout << "No unique nonce found ..Repeating with extra nonce!" << std::endl;
            }
    }
    catch (...)
    {
        std::cout << "API exception occured! \nPress key to abort.." << std::endl;
        std::getchar();
        return 1;
    }
    
    std::getchar();
	return 0;
}

//////////////////////////////////////*END MAIN*//////////////////////////////////////

void updateNoncesFile(BitcoinAPI& btc)
{
    int blkCnt {btc.getblockcount()};
    int fileCnt {0};
    {
        std::ifstream noncesFile("./nonces.txt", std::fstream::in);
        std::string unused;
        while (std::getline(noncesFile, unused))
            ++fileCnt;
        noncesFile.close();
    }      

    std::cout << " Current block size " << blkCnt << " blocks, File Size = " << fileCnt << std::endl; 
    
    std::ofstream noncesFile("./nonces.txt", std::fstream::app);
    for (int i=fileCnt; i < blkCnt; ++i)
    {
        blockinfo_t const response = btc.getblock(btc.getblockhash(i)); 
        noncesFile << response.nonce << "\n";
        if (i % 10000 == 0)
            std::cout << " Updating nonces file, size = " << i << std::endl;
    }
    
    noncesFile.close();
}


void readNoncesFile(std::vector<ULL>& nonces)
{
    nonces.clear();
    
    std::ifstream noncesFile("./nonces.txt", std::fstream::in);
    
    if (!noncesFile.is_open())
    {
        std::cout << " Nonces, file open failed!" << std::endl;
        return;
    }
    
    std::string unused;
    while (std::getline(noncesFile, unused))
    {
        try
        {
            nonces.push_back(std::stoull(unused));
        }
        catch(...)
        {
           std::cout << "error reading file..." << std::endl; 
        }
    }
    noncesFile.close();
}


void generateNewNonces(std::vector<ULL> const& nonces, std::vector<ULL>& newNonces, int op, int seed)
{
    ULL seedNonce{nonces[seed]};
    
    switch (op)
    {
        case 0: 
            for (auto& nonce : nonces)
            {
                newNonces.push_back((nonce | seedNonce));
            }
            break;
            
        case 1:
            for (auto& nonce : nonces)
            {
                newNonces.push_back((nonce & seedNonce));
            }
            break;
        
        case 2:
            for (auto& nonce : nonces)
            {
                newNonces.push_back((nonce ^ seedNonce));
            }
            break;
        
        default: 
            std::cout << "Incorrect nonces op!" << std::endl;
            break;
    }
    
}


