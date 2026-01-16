import serial
import binascii
import pymysql
import tkinter as tk
ser = serial.Serial(
    port='COM6',  # 串口号，根据你的实际情况进行更改
    baudrate=2400,  # 波特率，根据你的实际情况进行更改
    timeout=1  # 超时时间，根据你的需求进行更改
)
t=1

while(t):
  data = ser.read(4)


  if data != b'':
    # 将接受的16进制数据格式如b'h\x12\x90xV5\x12h\x91\n4737E\xc3\xab\x89hE\xe0\x16'
    #                      转换成b'6812907856351268910a3437333745c3ab896845e016'
    #                      通过[]去除前后的b'',得到我们真正想要的数据
    my_str = str(binascii.b2a_hex(data))[2:-1]
    a = my_str[0:2]
    print(my_str)
    print(a)
    c = int(a, 16)
    if c==1:
        a2 = my_str[2:4]
        c2=int(a2, 16)
        conn = pymysql.connect(host='127.0.0.1', user='root', passwd='123456', port=3306, db='clock', charset='utf8')
        cursor = conn.cursor()
        insert_query = "INSERT INTO movement (s_move,s_number) VALUES ( %s, %s)"  # 指定 's_id' 的值
        values = ('年', str(c2))  # 替换 your_id_value 为你要指定的 's_id' 值
        cursor.execute(insert_query, values)
        conn.commit()
        cursor.close()
        conn.close()

    if c==2:
        a2 = my_str[2:4]
        c2 = int(a2, 16)
        conn = pymysql.connect(host='127.0.0.1', user='root', passwd='123456', port=3306, db='clock', charset='utf8')
        cursor = conn.cursor()
        insert_query = "INSERT INTO movement (s_move,s_number) VALUES ( %s, %s)"  # 指定 's_id' 的值
        values = ('月', str(c2))  # 替换 your_id_value 为你要指定的 's_id' 值
        cursor.execute(insert_query, values)
        conn.commit()
        cursor.close()
        conn.close()

    if c==3:
        a2 = my_str[2:4]
        c2 = int(a2, 16)
        conn = pymysql.connect(host='127.0.0.1', user='root', passwd='123456', port=3306, db='clock', charset='utf8')
        cursor = conn.cursor()
        insert_query = "INSERT INTO movement ( s_move,s_number) VALUES ( %s, %s)"  # 指定 's_id' 的值
        values = ( '日', str(c2))  # 替换 your_id_value 为你要指定的 's_id' 值
        cursor.execute(insert_query, values)
        conn.commit()
        cursor.close()
        conn.close()
    if c==4:
        a2 = my_str[2:4]
        c2 = int(a2, 16)
        conn = pymysql.connect(host='127.0.0.1', user='root', passwd='123456', port=3306, db='clock', charset='utf8')
        cursor = conn.cursor()
        insert_query = "INSERT INTO movement (s_move,s_number) VALUES (%s, %s)"  # 指定 's_id' 的值
        values = ('时', str(c2))  # 替换 your_id_value 为你要指定的 's_id' 值
        cursor.execute(insert_query, values)
        conn.commit()
        cursor.close()
        conn.close()

    if c==5:
        a2 = my_str[2:4]
        c2 = int(a2, 16)
        conn = pymysql.connect(host='127.0.0.1', user='root', passwd='123456', port=3306, db='clock', charset='utf8')
        cursor = conn.cursor()
        insert_query = "INSERT INTO movement (s_move,s_number) VALUES (%s, %s)"  # 指定 's_id' 的值
        values = ( '分', str(c2))  # 替换 your_id_value 为你要指定的 's_id' 值
        cursor.execute(insert_query, values)
        conn.commit()
        cursor.close()
        conn.close()

    if c==7:
        a2 = my_str[2:4]
        c2 = int(a2, 16)
        a3 = my_str[4:6]
        c3 = int(a3, 16)
        a4 = my_str[6:8]
        c4 = int(a4, 16)

        # 将c2, c3, 和 c4 连接成一个字符串，格式为 c2-c3-c4
        s_number = f"{c2}分{c3}秒{c4}百毫秒"

        conn = pymysql.connect(host='127.0.0.1', user='root', passwd='123456', port=3306, db='clock', charset='utf8')
        cursor = conn.cursor()
        insert_query = "INSERT INTO movement (s_move, s_number) VALUES (%s, %s)"  # 使用%s格式
        values = ('定时器', s_number)  # 转换为字符串
        cursor.execute(insert_query, values)
        conn.commit()
        cursor.close()
        conn.close()
    if c==8:
        a2 = my_str[2:4]
        c2 = int(a2, 16)
        conn = pymysql.connect(host='127.0.0.1', user='root', passwd='123456', port=3306, db='clock', charset='utf8')
        cursor = conn.cursor()
        insert_query = "INSERT INTO movement (s_move,s_number) VALUES (%s, %s)"  # 指定 's_id' 的值
        values = ( '密码', str(c2))  # 替换 your_id_value 为你要指定的 's_id' 值
        cursor.execute(insert_query, values)
        conn.commit()
        cursor.close()
        conn.close()

    if c==9:
        conn = pymysql.connect(host='127.0.0.1', user='root', passwd='123456', port=3306, db='clock', charset='utf8')
        cursor = conn.cursor()
        insert_query = "INSERT INTO movement (s_move,s_number) VALUES (%s, %s)"  # 指定 's_id' 的值
        values = ( '歌曲', '《天鹅之死》')  # 替换 your_id_value 为你要指定的 's_id' 值
        cursor.execute(insert_query, values)
        conn.commit()
        cursor.close()
        conn.close()
    if c==10:
        a2 = my_str[2:4]
        c2 = int(a2, 16)
        conn = pymysql.connect(host='127.0.0.1', user='root', passwd='123456', port=3306, db='clock', charset='utf8')
        cursor = conn.cursor()
        insert_query = "INSERT INTO movement (s_move,s_number) VALUES (%s, %s)"  # 指定 's_id' 的值
        values = ( '节拍', str(c2))  # 替换 your_id_value 为你要指定的 's_id' 值
        cursor.execute(insert_query, values)
        conn.commit()
        cursor.close()
        conn.close()

    if c==11:
        conn = pymysql.connect(host='127.0.0.1', user='root', passwd='123456', port=3306, db='clock', charset='utf8')
        cursor = conn.cursor()
        insert_query = "INSERT INTO movement (s_move,s_number) VALUES (%s, %s)"  # 指定 's_id' 的值
        values = ( '屏幕','锁定' )  # 替换 your_id_value 为你要指定的 's_id' 值
        cursor.execute(insert_query, values)
        conn.commit()
        cursor.close()
        conn.close()

    if c==12:
        a2 = my_str[2:4]
        c2 = int(a2, 16)
        conn = pymysql.connect(host='127.0.0.1', user='root', passwd='123456', port=3306, db='clock', charset='utf8')
        cursor = conn.cursor()
        insert_query = "INSERT INTO movement (s_move,s_number) VALUES (%s, %s)"  # 指定 's_id' 的值
        values = ( '输入密码', str(c2))  # 替换 your_id_value 为你要指定的 's_id' 值
        cursor.execute(insert_query, values)
        conn.commit()
        cursor.close()
        conn.close()

    if c==13:
        conn = pymysql.connect(host='127.0.0.1', user='root', passwd='123456', port=3306, db='clock', charset='utf8')
        cursor = conn.cursor()
        insert_query = "INSERT INTO movement (s_move,s_number) VALUES (%s, %s)"  # 指定 's_id' 的值
        values = ( '锁', '被打开')  # 替换 your_id_value 为你要指定的 's_id' 值
        cursor.execute(insert_query, values)
        conn.commit()
        cursor.close()
        conn.close()







