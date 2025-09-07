#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'playRackO' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. STRING info
#  2. STRING rack
#  3. STRING pile
#

def stratA(card, rack, a_interval, h_val):
    pos = (card - 1) // a_interval
    low = pos * a_interval + 1
    high = (pos + 1) * a_interval
    
    before = 0
    if pos > 0 and rack[pos - 1] > rack[pos]:
        before += 1
    if pos < len(rack) - 1 and rack[pos + 1] < rack[pos]:
        before += 1
    
    if low <= rack[pos] <= high:
        return -1
    
    rack[pos] = card
    after = 0
    if pos > 0 and rack[pos - 1] > rack[pos]:
        after += 1
    if pos < len(rack) - 1 and rack[pos + 1] < rack[pos]:
        after += 1
    
    return h_val - before + after
    
    
def stratB(card, rack, h_val):
    for i in range(len(rack) - 2):
        if rack[i + 1] < rack[i]:
            if card < rack[i + 1] and rack[i + 1] < rack[i + 2]:
                if i > 0 and rack[i - 1] < rack[i] and rack[i - 1] > card:
                    h_val += 1
                rack[i] = card
                h_val -= 1
                return h_val
                
            if rack[i] < card and card < rack[i + 2]:
                rack[i + 1] = card
                h_val -= 1
                return h_val
        elif rack[i + 2] < rack[i + 1]:
            if rack[i] < card and card < rack[i + 2]:
                rack[i + 1] = card
                h_val -= 1
                return h_val
            if rack[i] < rack[i + 1] and rack[i + 1] < card:
                if i < len(rack) - 3 and rack[i + 2] < rack[i + 3] and rack[i + 3] < card:
                    h_val += 1
                rack[i + 2] = card
                h_val -= 1
                return h_val
    return -1

def playRackO(info, rack, pile):
    info = info.split()
    s, n = int(info[0]), int(info[1])
    
    rack = list(map(int, rack.split(' ')))
    pile = list(map(int, pile.split(' ')))
    
    a_interval = n // s
    if n % s != 0:
        a_interval += 1
    
    h_val = 0
    for i in range(1, len(rack)):
        if rack[i] < rack[i - 1]:
            h_val += 1
    
    if h_val == 0:
        rack = list(map(str, rack))
        return ' '.join(rack)
    
    for c in pile:
        racka = rack[:]
        rackb = rack[:]
        a_h = stratA(c, racka, a_interval, h_val)
        b_h = stratB(c, rackb, h_val)
        
        if (a_h <= b_h or b_h == -1) and a_h != -1 and a_h <= h_val:
            h_val = a_h
            rack = racka[:]
        elif (b_h < a_h or a_h == -1) and b_h != -1 and b_h <= h_val:
            h_val = b_h
            rack = rackb[:]
        
        if h_val == 0:
            break
    
    rack = list(map(str, rack))
    return ' '.join(rack)
        
    # Write your code here
if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    info = input()

    rack = input()

    pile = input()

    result = playRackO(info, rack, pile)

    fptr.write(result + '\n')

    fptr.close()