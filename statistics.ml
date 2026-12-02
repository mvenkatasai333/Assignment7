let mean xs =
  List.fold_left (fun s x -> s +. float_of_int x) 0.0 xs
  /. float_of_int (List.length xs)

let median xs =
  let sorted = List.sort compare xs in
  let n = List.length sorted in
  if n mod 2 = 1 then float_of_int (List.nth sorted (n / 2))
  else (float_of_int (List.nth sorted (n / 2 - 1)) +.
        float_of_int (List.nth sorted (n / 2))) /. 2.0

module Counts = Map.Make(Int)
let mode xs =
  let counts = List.fold_left (fun acc x ->
    let n = match Counts.find_opt x acc with Some n -> n | None -> 0 in
    Counts.add x (n + 1) acc) Counts.empty xs in
  let pairs = Counts.bindings counts in
  let best = List.fold_left (fun m (_, n) -> max m n) 0 pairs in
  pairs |> List.filter (fun (_, n) -> n = best) |> List.map fst

let () =
  try
    let xs = Array.to_list Sys.argv |> List.tl |> List.map int_of_string in
    if xs = [] then failwith "Provide integers as arguments.";
    Printf.printf "Mean: %.2f\nMedian: %.2f\nMode: %s\n"
      (mean xs) (median xs)
      (String.concat ", " (List.map string_of_int (mode xs)))
  with Failure msg -> prerr_endline msg; exit 1
