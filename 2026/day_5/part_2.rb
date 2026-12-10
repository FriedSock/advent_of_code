# SPDX-License-Identifier: MIT AND LicenseRef-NoAiLicense-Addendum
# SPDX-FileCopyrightText: 2026 Jack Bracewell
#
# This file is licensed under the MIT License with the NoAiLicense Addendum.
# You may use, modify, and distribute this file under the MIT License terms,
# EXCEPT that this file may NOT be used to train, fine-tune, validate, or
# otherwise improve any machine learning, generative AI, large language model
# (LLM), or similar technology, whether existing or yet to be invented.
# See LICENSE for full terms

Button = Struct.new(:name, :function, :args) do
  def call(screen_val)
    function.call(screen_val, *args)
  end
end

APPEND = ->(screen_val, value) do
  if screen_val == 0
    value
  else
    (screen_val.to_s + value.to_s).to_i
  end
end
MULTIPLY = ->(screen_val, value) { screen_val * value }
DIVIDE = ->(screen_val, value) { screen_val / value }
RENAME = ->(screen_val, r1, r2) do
  screen_val.to_s.gsub(r1, r2).to_i
end
OCT = ->(screen_val) do
  screen_val.to_s(8).to_i
end
BACKSPACE = ->(screen_val) do
  screen_val.to_s[0..-2].to_i
end


def parse_command(command)
  regex = /\[(\d+)\]/
  if regex.match? command
    return Button.new(name: 'APPEND', function: APPEND, args: [regex.match(command)[1].to_i])
  end

  regex = /\[\*(\d+)\]/
  if regex.match? command
    return Button.new(name: 'MULTIPLY', function: MULTIPLY, args: [regex.match(command)[1].to_i])
  end

  regex = /\[\/(\d+)\]/
  if regex.match? command
    return Button.new(name: 'DIVIDE', function: DIVIDE, args: [regex.match(command)[1].to_i])
  end

  regex = /\[(\d+)\->(\d+)\]/
  if regex.match? command
    matches = regex.match(command)
    return Button.new(name: 'RENAME', function: RENAME, args: [matches[1], matches[2]])
  end

  regex = /\[oct\]/
  if regex.match? command
    return Button.new(name: 'OCT', function: OCT)
  end

  regex = /\[bksp\]/
  if regex.match? command
    Button.new(name: 'BACKSPACE', function: BACKSPACE)
  end
end

MAX_4_DIGITS = ->(screen_val) {
  screen_val > 9999 ? 0 : screen_val
}

commands = DATA.read.strip.split(' ').map { parse_command it }
commands.map { it.function = it.function >> MAX_4_DIGITS }

total_reachable_values = Set.new
new_values_last_iteration = Set.new([0])


loop do
  new_values_this_iteration = Set.new

  new_values_last_iteration.each do |screen_value|
    commands.each do |command|
      new_value = command.call(screen_value)
      new_values_this_iteration.add(new_value) if !total_reachable_values.include? new_value
    end
  end
  break if new_values_this_iteration.empty?
  new_values_last_iteration = new_values_this_iteration
  total_reachable_values += new_values_last_iteration
end

puts "total: #{total_reachable_values.sum}"


__END__
[*8] [oct] [0->9] [*7] [/2] [1->9] [bksp] [3] [2]
