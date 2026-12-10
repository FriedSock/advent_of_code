# SPDX-License-Identifier: MIT AND LicenseRef-NoAiLicense-Addendum
# SPDX-FileCopyrightText: 2026 Jack Bracewell
#
# This file is licensed under the MIT License with the NoAiLicense Addendum.
# You may use, modify, and distribute this file under the MIT License terms,
# EXCEPT that this file may NOT be used to train, fine-tune, validate, or
# otherwise improve any machine learning, generative AI, large language model
# (LLM), or similar technology, whether existing or yet to be invented.
# See LICENSE for full terms

initial_robot_index = 0
sequence = "roygbv".split('')

program = DATA.read.chomp.split('')

wrap = ->(d) {
  d.positive? ? d : d + 6
}

distance = ->(robot_index) do
  ->(instruction) do
    waypoint_index = sequence.index(instruction)
    wrap[waypoint_index - robot_index].tap do
      robot_index = waypoint_index
    end
  end
end

rebuild_program = ->(program, robot_index) do
  counts = program.group_by(&:itself).transform_values(&:count)
  "".tap do |new_program|
    while(!counts.empty?) do
      furthest = counts.keys.max_by { distance[robot_index][it] }
      new_program << furthest * counts.delete(furthest)
      robot_index = sequence.index(furthest)
    end
  end
end

longer_program = rebuild_program[program, initial_robot_index].split('')
puts longer_program.map(&distance[initial_robot_index]).reduce(:+)

__END__
obovrbrrorbybvborbybobrrbyoryyorbboyrybyyryvbyvoryyboyrbrvoobyrbroryoyobvvyooybbyvorvryvroororoooobbyvyryvboryyvbyvvorrbbryobooovvvyrvbobryyvbrobrrybbryrovbvoorooyrrborbrobrrbyvrryyrooborvrvrvrrrbryroybbrybyorbvyrrrybybrroyborryoyrboobbyybbyyvooryrrbvvborybyrororovyvvroyboybvovovvbrvvvoybbrrryoryrbyrbroboyorboyvvyrvbrvyrorryoovyrbrrobrrooobybbbbbbyoyorryrrovbyybbbyroobbyryroorvbvrrbboyyyrvbobybvybyyrrorbyyyyboyyybvryvoobvybovobrrrovbovrvoyrvvbyobbyorbbrybbyryyvovobororyrvyrrroyyvbyyorrrrrbyyryyoovvrrovobovoyyrobboyobybvryybyybyrbovooyyvrrrbrrybooybrvyyoryyoroyybvyvorvvbyyoyvovbbyrvbovrbyvoyrvbvvooyoryyrrbbbyobovrvvyoyrrbyyrvvbybvyobovbyyvorobrybbrorrbbbrvorvoyyybryrrrrbrobyyyrbbryvvobbbvybvvbrrbbrrrorrvyrbbrrbrrrbvbvbrbbbyvrorvoyovroyyryyvbbyybvoyybbyrobyobrbvbyybyyryrvbyrbrbrbyorybyyorryybrrbrbvyyvbbvyybvyoobyrvbovborbbyoybrrvyyvbyvrborvrbbbryvyryyoyvrvyrvyyrrybrorovovbvvvobooyvrvbyyoyrybrrobbvybvvvbryobboyrbrbyoyvvvboybrbrbbobybyyrbroyvbyvovrvbvbooovovbryobovrrryoryrybrybbvrvyrbvybrbrobobbyovrbbrrbbbryyorrbbvbyyorvvrrbbbborbovvrovvorooorro
