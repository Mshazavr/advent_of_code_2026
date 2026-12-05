from dataclasses import dataclass

SMALL_FILE = "tests/small.txt"
BIG_FILE = "tests/big.txt"


@dataclass
class Append:
    value: int
    
@dataclass
class Mult:
    value: int
    
@dataclass
class Div:
    value: int
    
@dataclass 
class Trans:
    from_value: int 
    to_value: int
    
class Oct:
    pass

class Bksp:
    pass

Instruction = Append | Mult | Div | Trans | Oct | Bksp

def parse_instruction(line: str) -> Instruction:
    line = line.strip()
    assert(line[0] == '[' and line[-1] == ']')
    line = line[1:-1]
    
    if line == 'oct':
        return Oct()

    if line == 'bksp':
        return Bksp()
    
    if line[0] == '*':
        return Mult(int(line[1:]))
    
    if line[0] == '/':
        return Div(int(line[1:]))
    
    if "->" in line:
        values = line.split("->")
        return Trans(from_value = int(values[0]), to_value = int(values[1]))
    
    return Append(value=int(line))


def parse_instructions(line: str) -> list[Instruction]:
    return [
        parse_instruction(inst) 
        for inst in line.split()
    ]
    
def apply_instruction(value: int, instruction: Instruction) -> int:
    if isinstance(instruction, Append):
        assert(instruction.value < 10)
        return value * 10 + instruction.value
    if isinstance(instruction, Mult):
        return value * instruction.value
    if isinstance(instruction, Div):
        return value // instruction.value
    if isinstance(instruction, Trans):
        assert(instruction.from_value < 10)
        assert(instruction.to_value < 10)
        return int(str(value).replace(str(instruction.from_value), str(instruction.to_value)))
    if isinstance(instruction, Oct):
        digits = []
        while value > 0:
            digits.append(str(value % 8))
            value = value // 8
        if (digits == []):
            digits = ['0']
        return int("".join(reversed(digits)))
    if isinstance(instruction, Bksp):
        return value // 10
    
    assert(False)


def main():
    with open(BIG_FILE) as f:
        content = f.read()
        
    instructions = parse_instructions(content)
    
    values = set([0])
    while(True):
        new_values = set()
        for value in values:
            for instruction in instructions:
                new_value = apply_instruction(value, instruction)
                if (new_value > 9999):
                    continue
                if not new_value in values:
                    new_values.add(new_value)
        
        if not new_values:
            break
        values.update(new_values)
        
    print(sum(values))
        
            
if __name__ == "__main__":
    main()