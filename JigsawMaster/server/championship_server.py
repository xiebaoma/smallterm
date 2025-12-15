#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
拼图游戏比赛模式云端排行榜服务器
端口：55000
支持插入和查询操作
"""

import json
import sqlite3
import os
import sys
import time
from datetime import datetime
from http.server import HTTPServer, BaseHTTPRequestHandler
from urllib.parse import urlparse
import threading

# 数据库文件路径
DB_FILE = "championship_rankings.db"

class ChampionshipHandler(BaseHTTPRequestHandler):
    """处理HTTP请求的处理器"""
    
    def do_POST(self):
        """处理POST请求"""
        try:
            # 读取请求体
            content_length = int(self.headers.get('Content-Length', 0))
            post_data = self.rfile.read(content_length)
            
            # 解析JSON数据
            try:
                data = json.loads(post_data.decode('utf-8'))
            except json.JSONDecodeError:
                self.send_error_response(400, "Invalid JSON format")
                return
            
            action = data.get('action')
            
            if action == 'insert':
                self.handle_insert(data)
            elif action == 'query':
                self.handle_query(data)
            else:
                self.send_error_response(400, f"Unknown action: {action}")
                
        except Exception as e:
            self.send_error_response(500, f"Server error: {str(e)}")
    
    def handle_insert(self, data):
        """处理插入记录请求"""
        try:
            username = data.get('username')
            difficulty = data.get('difficulty')
            first_time = data.get('first_time')
            second_time = data.get('second_time')
            third_time = data.get('third_time')
            total_time = data.get('total_time')
            
            # 验证数据
            if not all([username, difficulty, first_time is not None, 
                       second_time is not None, third_time is not None, 
                       total_time is not None]):
                self.send_error_response(400, "Missing required fields")
                return
            
            # 连接数据库
            conn = sqlite3.connect(DB_FILE)
            cursor = conn.cursor()
            
            # 创建表（如果不存在）
            cursor.execute('''
                CREATE TABLE IF NOT EXISTS championship_mode (
                    id INTEGER PRIMARY KEY AUTOINCREMENT,
                    username TEXT NOT NULL,
                    difficulty TEXT NOT NULL,
                    first_time INTEGER NOT NULL,
                    second_time INTEGER NOT NULL,
                    third_time INTEGER NOT NULL,
                    total_time INTEGER NOT NULL,
                    timestamp TEXT NOT NULL
                )
            ''')
            
            # 插入记录
            timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
            cursor.execute('''
                INSERT INTO championship_mode 
                (username, difficulty, first_time, second_time, third_time, total_time, timestamp)
                VALUES (?, ?, ?, ?, ?, ?, ?)
            ''', (username, difficulty, first_time, second_time, third_time, total_time, timestamp))
            
            conn.commit()
            conn.close()
            
            # 发送成功响应
            response = {
                'status': 'success',
                'message': 'Record inserted successfully'
            }
            self.send_json_response(200, response)
            
        except Exception as e:
            self.send_error_response(500, f"Insert error: {str(e)}")
    
    def handle_query(self, data):
        """处理查询记录请求"""
        try:
            difficulty = data.get('difficulty')
            
            if not difficulty:
                self.send_error_response(400, "Missing difficulty parameter")
                return
            
            # 连接数据库
            conn = sqlite3.connect(DB_FILE)
            cursor = conn.cursor()
            
            # 查询前5名记录
            cursor.execute('''
                SELECT username, first_time, second_time, third_time, total_time, timestamp
                FROM championship_mode
                WHERE difficulty = ?
                ORDER BY total_time ASC
                LIMIT 5
            ''', (difficulty,))
            
            records = []
            for row in cursor.fetchall():
                records.append({
                    'username': row[0],
                    'first_time': row[1],
                    'second_time': row[2],
                    'third_time': row[3],
                    'total_time': row[4],
                    'timestamp': row[5]
                })
            
            conn.close()
            
            # 发送成功响应
            response = {
                'status': 'success',
                'records': records
            }
            self.send_json_response(200, response)
            
        except Exception as e:
            self.send_error_response(500, f"Query error: {str(e)}")
    
    def send_json_response(self, status_code, data):
        """发送JSON响应"""
        response_json = json.dumps(data, ensure_ascii=False)
        self.send_response(status_code)
        self.send_header('Content-Type', 'application/json; charset=utf-8')
        self.send_header('Access-Control-Allow-Origin', '*')
        self.end_headers()
        self.wfile.write(response_json.encode('utf-8'))
    
    def send_error_response(self, status_code, message):
        """发送错误响应"""
        response = {
            'status': 'error',
            'message': message
        }
        self.send_json_response(status_code, response)
    
    def log_message(self, format, *args):
        """重写日志方法，输出到标准输出"""
        sys.stdout.write("%s - - [%s] %s\n" %
                        (self.address_string(),
                         self.log_date_time_string(),
                         format % args))
        sys.stdout.flush()


def run_server(port=55000):
    """运行服务器"""
    server_address = ('', port)
    httpd = HTTPServer(server_address, ChampionshipHandler)
    
    print(f"拼图游戏云端排行榜服务器启动")
    print(f"监听端口: {port}")
    print(f"数据库文件: {DB_FILE}")
    print(f"服务器地址: http://0.0.0.0:{port}")
    print("按 Ctrl+C 停止服务器")
    
    try:
        httpd.serve_forever()
    except KeyboardInterrupt:
        print("\n服务器正在关闭...")
        httpd.shutdown()
        print("服务器已关闭")


def daemonize():
    """将进程转换为守护进程"""
    try:
        pid = os.fork()
        if pid > 0:
            # 父进程退出
            sys.exit(0)
    except OSError as e:
        sys.stderr.write(f"fork #1 failed: {e}\n")
        sys.exit(1)
    
    # 脱离父进程环境
    os.chdir("/")
    os.setsid()
    os.umask(0)
    
    # 第二次fork
    try:
        pid = os.fork()
        if pid > 0:
            # 父进程退出
            sys.exit(0)
    except OSError as e:
        sys.stderr.write(f"fork #2 failed: {e}\n")
        sys.exit(1)
    
    # 重定向标准文件描述符
    sys.stdout.flush()
    sys.stderr.flush()
    si = open(os.devnull, 'r')
    so = open(os.devnull, 'a+')
    se = open(os.devnull, 'a+')
    os.dup2(si.fileno(), sys.stdin.fileno())
    os.dup2(so.fileno(), sys.stdout.fileno())
    os.dup2(se.fileno(), sys.stderr.fileno())


if __name__ == '__main__':
    # 检查是否以守护进程模式运行
    if len(sys.argv) > 1 and sys.argv[1] == '--daemon':
        print("以守护进程模式启动...")
        daemonize()
    
    # 切换到脚本所在目录
    script_dir = os.path.dirname(os.path.abspath(__file__))
    os.chdir(script_dir)
    
    # 运行服务器
    run_server(55000)

