
EXACT = ->(x, y) { [x, y] }

RELATIVE = ->(x_offset, y_offset, relative_point) do
  x, y = *call_instruction(relative_point)
  [x + x_offset, y + y_offset]
end

BETWEEN = ->(point1, point2) do
  x1, y1 = *call_instruction(point1)
  x2, y2 = *call_instruction(point2)
  [(x1 + x2) / 2, (y1 + y2) / 2]
end

# HVQP is between JVC and X
# =  X is reverse between HVQP and JVC
# AND JVC is reverse between HVQP and X
#
# HVQP.x = (X.x + JVC.x) / 2
# HVQP.y = (X.y + JVX.y) / 2

# 2 HVQP.x = X.x + JVC.x
# X.x = 2HVQP.x - JVC.x
# X.y = 2HVQP.y - JVC.y

REVERSE_BETWEEN = ->(point1, point2) do
  x1, y1 = *call_instruction(point1)
  x2, y2 = *call_instruction(point2)
  [(2*x1) - x2, (2*y1) - y2]
end

Formula = Struct.new(:name, :function, :args, :raw) do
  def not_visited?
    !@visited
  end

  def set_visited!
    @visited = true
  end

  def call
    function.call(*args).tap do |value|
      # If we are in here, we know we found
      # a concrete value so we can save it on
      # the instruction

      @instruction.set_value(value)
    end
  end

  def set_instruction(instruction)
    @instruction = instruction
  end
end


$instructions = {}

class Instruction
  def initialize
    @seen = false
    @formulas = []
  end

  def set_seen!
    @seen = true
  end

  def set_unseen!
    @seen = true
  end

  def set_value(value)
    @value = value
  end

  def seen?
    @seen
  end

  attr_reader :formulas, :value

  def add_formula(formula)
    @formulas << formula
    formula.set_instruction(self)
  end
end

class DeadEndOrLoopError < StandardError; end
def add_instruction(index, formula)
  $instructions[index] ||= Instruction.new
  $instructions[index].add_formula(formula)
end

def call_instruction(index)
  puts "finding #{index}"
  instruction = $instructions[index]

  if instruction.value
    puts "returning #{index}, we already found it"
    return instruction.value
  end

  if instruction.seen?
    raise DeadEndOrLoopError
  end

  instruction.set_seen!

  instruction.formulas.each do |formula|
    puts "evaluating #{formula.raw}"
    begin
      return formula.call
    rescue DeadEndOrLoopError
      puts 'received rollback'
    end
  end

  puts 'rolling back, all routes tried and failed'
  instruction.set_unseen!
  raise DeadEndOrLoopError
end

def parse_instruction(command)
  regex = /(\w+) is at (\-?\d+),(\-?\d+)/
  if regex.match? command
    matches = regex.match(command)
    add_instruction(
      matches[1],
      Formula.new(
        raw: command,
        name: 'EXACT',
        function: EXACT,
        args: [matches[2].to_i, matches[3].to_i]
      )
    )
  end

  regex = /(\w+) is ((?:\-|\+)\d+),((?:\-|\+)\d+) from (\w+)/
  if regex.match? command
    matches = regex.match(command)
    add_instruction(
      matches[1],
      Formula.new(
        raw: command,
        name: 'RELATIVE',
        function: RELATIVE,
        args: [matches[2].to_i, matches[3].to_i, matches[4]]
      )
    )

    # if A is x,y from B, B is also -x,-y from A
    add_instruction(
      matches[4],
      Formula.new(
        raw: command,
        name: 'REVERSE_RELATIVE',
        function: RELATIVE,
        args: [-matches[2].to_i, -matches[3].to_i, matches[1]]
      )
    )
  end

  regex = /(\w+) is between (\w+) and (\w+)/
  if regex.match? command
    matches = regex.match(command)

    add_instruction(
      matches[1],
      Formula.new(
        raw: command,
        name: 'BETWEEN',
        function: BETWEEN,
        args: [matches[2], matches[3]]
      )
    )

    # If we dont have a "normal" way of finding
    # something, we can put a reverse instruction in
    add_instruction(
      matches[2],
      Formula.new(
        raw: command,
        name: 'REVERSE_BETWEEN',
        function: REVERSE_BETWEEN,
        args: [matches[1], matches[3]]
      )
    )
    add_instruction(
      matches[3],
      Formula.new(
        raw: command,
        name: 'REVERSE_BETWEEN',
        function: REVERSE_BETWEEN,
        args: [matches[1], matches[2]]
      )
    )
  end
end

data = DATA.read.split("\n")
data.each { parse_instruction it }
puts call_instruction('X')

__END__
A is at 0,0
A is between SHOVEL and X
SHOVEL is 10,10 from X
