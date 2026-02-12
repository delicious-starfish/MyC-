YELLOW=\\033[33m
WHITE=\\033[37m
ORIGINAL=\\033[0m
if [ "$#" -eq 0 -o "$1" == "-h" -o "$1" == "-help" ]; then
    echo "Usage: $0 <source_code> <Debugging:MEM/GDB/NONE> [<INPUT:input_file/ALL/STDIN> <OUTPUT:output_file/DUAL/STDOUT>"
    echo "本脚本旨在便利化, 自动化C++代码测试, 由Starfish_Can开发."
    echo -e "${YELLOW}Debugging: 便于使用者进行Debug的选项${WHITE}"
    echo "- NONE    开启O2优化, 无其它编译选项"
    echo "- GDB     关闭所有优化, 保留调用栈, 便于检查"
    echo "- MEM     关闭所有优化, 并且在运行时会检测所有的非法内存访问"
    echo -e "${YELLOW}INPUT: 自动化输入, 输入文件都应当放在input文件夹中, 基于Pipeline实现${WHITE}"
    echo "- 指定文件 直接输入文件名即可，无需添加路径"
    echo "- ALL     将所有input文件夹中的输入文件都按次输入"
    echo "- STDIN   控制台输入"
    echo -e "${YELLOW}OUTPUT: 输出文件会直接在根目录下生成，每次脚本运行都会先删除这些文件。${WHITE}"
    echo "- 指定文件 如一次脚本运行中有多次运行代码，那么输出结果会被追加入指定的文件中"
    echo "- DUAL    每次都会输出入一个新的文件中，这个新的文件将会与其输入文件同名"
    echo "- STDOUT  在控制台中输出"
    exit 1
fi

rm -r ./*.out

# 输入参数合法性校验
input_legal=True
if [ "$#" -lt 1 -o "$#" -ne 4 ]; then
    input_legal=False
fi

if [ "$input_legal" == "False" ]; then
    echo -e "${YELLOW}输入不合法${WHITE}"
    echo "Usage: $0 <source_code> <Debugging:MEM/GDB/NONE> [<INPUT:input_file/ALL/STDIN> <OUTPUT:output_file/DUAL/STDOUT>"
    echo "如有更多疑问， 请直接运行bash run.sh"
    exit 1
fi


source_code=./src/$1
src_fullname=$1
basename=${src_fullname%.*}
compile_options=-O2
bin_path=./bin/$basename

if [ "$2" == "MEM" ]; then
    compile_options="-o ./bin/$basename -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer"
fi
if [ "$2" == "GDB" ]; then
    compile_options="-o ./bin/$basename -g -O0 -fno-omit-frame-pointer"
fi
if [ "$2" == "NONE" ]; then
    compile_options="-o ./bin/$basename -O2"
    echo -e "${YELLOW}Compiling without debugging${WHITE}"
fi


g++ $source_code $compile_options

if [ $? -ne 0 ]; then
    echo -e "${YELLOW}Compilation failed${WHITE}"
    exit 1
fi
echo -e "${YELLOW}Executing...${WHITE}"

# GDB 模式不解析后面的参数
if [ "$2" == "GDB" ]; then
    gdb $bin_path
    exit 0
fi

INPUT_MODE=STDIN
INPUT_FILE=UNKNOWN
if [ "$#" -ge 2 ]; then
    INPUT_MODE=$3
    if [ $INPUT_MODE != "ALL" -a $INPUT_MODE != "STDIN" ]; then
        INPUT_MODE=FILE
        INPUT_FILE=$3
        INPUT_BASE=${INPUT_FILE%.*}
        if [ $INPUT_FILE == $INPUT_BASE ]; then
            INPUT_FILE=$INPUT_FILE.in
        fi
    fi
fi


OUTPUT_MODE=STDOUT
OUTPUT_FILE=UNKNOWN
if [ "$#" -ge 2 ]; then
    OUTPUT_MODE=$4
    if [ $OUTPUT_MODE != "DUAL" -a $OUTPUT_MODE != "STDOUT" ]; then
        OUTPUT_MODE=FILE
        OUTPUT_FILE=$4
        OUTPUT_BASE=${OUTPUT_FILE%.*}
        if [ $OUTPUT_FILE == $OUTPUT_BASE ]; then
            OUTPUT_FILE=$OUTPUT_FILE.out
        fi
    fi
fi


if [ $INPUT_MODE != "ALL" ]; then
    INPUT_COMMAND=""
    OUTPUT_COMMAND=""
    if [ $INPUT_MODE == "FILE" ]; then
        INPUT_COMMAND="< ./input/$INPUT_FILE"
    fi

    if [ $OUTPUT_MODE == "FILE" ]; then
        OUTPUT_COMMAND="> $OUTPUT_FILE"
    elif [ $OUTPUT_MODE == "DUAL" ]; then
        INPUT_BASE=${INPUT_FILE%.*}
        OUTPUT_COMMAND="> $INPUT_BASE.out"
    fi
    eval "$bin_path $INPUT_COMMAND $OUTPUT_COMMAND"
else
    echo -e "${YELLOW}将所有的input文件输入${ORIGINAL}"
    INPUT_FILES=($(ls ./input/*))
    for INPUT_FILE in ${INPUT_FILES[@]}; do
        INPUT_COMMAND="< $INPUT_FILE"
        OUTPUT_COMMAND=""
        if [ "$OUTPUT_MODE" == "FILE" ]; then
            # 注意这里是追加
            OUTPUT_COMMAND=">> $OUTPUT_FILE"
        elif [ $OUTPUT_MODE == "DUAL" ]; then
            INPUT_BASE=${INPUT_FILE%.*}
            INPUT_BASE=${INPUT_BASE##*/}
            OUTPUT_COMMAND="> $INPUT_BASE.out"
        fi

        eval "$bin_path $INPUT_COMMAND $OUTPUT_COMMAND"
    done
    echo -e "${YELLOW}执行完毕${ORIGINAL}"
fi
