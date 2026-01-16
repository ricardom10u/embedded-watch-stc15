import tkinter as tk
import pymysql

def update_ui():
    conn = pymysql.connect(host='127.0.0.1', user='root', passwd='123456', port=3306, db='clock', charset='utf8')
    cursor = conn.cursor()
    cursor.execute("SELECT * FROM movement")
    results = cursor.fetchall()
    cursor.close()
    conn.close()

    text_widget.delete("1.0", tk.END)  # 清空文本框内容

    for row in results:
        s_id, s_move, s_number = row
        if s_move.lower() == '歌曲':  # 使用lower()方法进行大小写不敏感比较
            text_widget.insert(tk.END, f"{s_id}: , 播放{s_move}{s_number}\n")
        if s_move.lower() == '屏幕':
            text_widget.insert(tk.END, f"{s_id}: , 屏幕已被锁定\n")
        if s_move.lower() == '输入密码':
            text_widget.insert(tk.END, f"{s_id}: , 尝试用密码{s_number}打开屏幕\n")
        else:
            text_widget.insert(tk.END, f"{s_id}: , 将{s_move}改变为{s_number}\n")

    root.after(1000, update_ui)  # 每1000毫秒（1秒）调用update_ui函数

root = tk.Tk()
root.title("数据库内容实时显示")

text_widget = tk.Text(root)
text_widget.pack()

update_ui()  # 初始更新UI界面

root.mainloop()
