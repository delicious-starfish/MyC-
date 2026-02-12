# 数据生成器 正确代码 待测试代码
if [ "$#" -eq 0 ]; then
    echo "Usage $0 <source_code> <generator> [<correct_code>]"
fi

SOURCE_CODE=$1
GENRATOR=$2
CORRECT_CODE="${SOURCE_CODE%.cpp}_correct.cpp"
if [ "$#" -eq 3 ]; then
    CORRECT_CODE=$3
fi
# echo $SOURCE_CODE, $GENRATOR, $CORRECT_CODE

compile_options=-O2
g++ $SOURCE_CODE -o a1.out $compile_options
g++ $GENRATOR -o g.out $compile_options
g++ $CORRECT_CODE -o a2.out $compile_options


while true; do
    ./g.out > temp.txt
    ./a1.out < temp.txt > result.txt
    ./a2.out < temp.txt > result2.txt

    if ! diff result.txt result2.txt > /dev/null 2>&1; then
        echo "Found difference!"
        echo "Input saved in temp.txt"
        echo "a1.out output saved in result.txt"
        echo "a2.out output saved in result2.txt"
        break
    fi

    echo "Results are same, trying again..."

done

