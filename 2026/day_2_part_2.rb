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
