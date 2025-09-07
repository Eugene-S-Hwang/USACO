# Senior Division Programming Question from 2021-2022 Contest 1

for i in range(5):
    clock = input()
    val = [1, 1, 2, 3, 5]
    hr = 0
    min = 0
    sec = 0

    for i in range(5):
        if(clock[i] == 'R'):
            hr += val[i]
        elif(clock[i] == 'G'):
            min += val[i]
        elif(clock[i] == 'B'):
            sec += val[i]
        elif(clock[i] == 'C'):
            min += val[i]
            sec += val[i]
        elif(clock[i] == 'M'):
            hr += val[i]
            sec += val[i]
        elif(clock[i] == 'Y'):
            hr += val[i]
            min += val[i]

    min *= 5
    sec *= 5
    result = ""

    if(sec >= 60):
        min += sec // 60
        sec %= 60
    if(min >= 60):
        hr += min // 60
        min %= 60
    if(hr >= 12):
        hr %= 12

    if(hr < 10):
        result += '0'
    result += str(hr) + ":"

    if(min < 10):
        result += '0'
    result += str(min) + ":"

    if(sec < 10):
        result += '0'
    result += str(sec)

    print(result)