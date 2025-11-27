import codecs
import os

# 需要转换的文件列表
files_to_convert = [
    'workerManager.cpp', 
    'workerManager.h', 
    'boss.cpp', 
    'boss.h', 
    'employee.cpp', 
    'employee.h', 
    'manager.cpp', 
    'manager.h', 
    '职工管理系统.cpp', 
    'worker.h'
]

for file_path in files_to_convert:
    if not os.path.exists(file_path):
        print(f"文件不存在，跳过: {file_path}")
        continue

    content = ""
    success = False

    # 尝试用 GBK 读取 (Windows 默认常见编码)
    try:
        with codecs.open(file_path, 'r', 'gbk') as f:
            content = f.read()
        success = True
        print(f"成功以 GBK 读取: {file_path}")
    except UnicodeDecodeError:
        # 如果 GBK 失败，尝试 UTF-8 (可能已经是 UTF-8)
        try:
            with codecs.open(file_path, 'r', 'utf-8') as f:
                content = f.read()
            print(f"文件似乎已经是 UTF-8，跳过转换: {file_path}")
            # 既然已经是 UTF-8，不需要重写，除非为了确保无 BOM，但这里暂时忽略
            continue 
        except UnicodeDecodeError:
            print(f"无法识别文件编码，跳过: {file_path}")
            continue

    if success:
        # 以 UTF-8 写入
        try:
            with codecs.open(file_path, 'w', 'utf-8') as f:
                f.write(content)
            print(f"已转换为 UTF-8: {file_path}")
        except Exception as e:
            print(f"写入文件时出错 {file_path}: {e}")
