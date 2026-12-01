require "fileutils"
require "open3"

def median(samples)
  sorted = samples.sort
  middle = sorted.length / 2
  sorted.length.odd? ? sorted[middle] : (sorted[middle - 1] + sorted[middle]) / 2.0
end

def latency_reduction(inlined, out_of_line)
  out_of_line.zero? ? Float::NAN : 100.0 * (1.0 - inlined / out_of_line)
end

abort "Usage: ruby run.rb BENCHMARK GNUPLOT OUTPUT_DIR" unless ARGV.length == 3
benchmark, gnuplot, output = ARGV
benchmark = File.expand_path(benchmark)
runs = Integer(ENV.fetch("RUNS", "3"), 10)
abort "RUNS must be positive" unless runs.positive?

seed = ENV["SEED"]
seed_args = seed ? ["--seed=#{seed}"] : []
FileUtils.mkdir_p(output)
rows = [0, *(2..10)].map do |size|
  puts "Measuring --elements=#{size} (#{runs} runs)"
  measurements = Array.new(runs) do
    stdout, stderr, status = Open3.capture3(benchmark, "--elements=#{size}", *seed_args)
    abort "Benchmark failed for #{size}: #{stderr}" unless status.success?

    results = stdout.lines.to_h do |line|
      name, ns = line.split
      [name, Float(ns)]
    end
    %w[inlined out_of_line].map do |name|
      ns = results.fetch(name)
      abort "Invalid timing for #{name} at size #{size}: #{ns}" unless ns.finite? && ns >= 0

      ns
    end
  end
  inlined, out_of_line = measurements.transpose.map { |samples| median(samples) }
  reduction = latency_reduction(inlined, out_of_line)
  reductions = measurements.map { |pair| latency_reduction(*pair) }.select(&:finite?)
  low, high = reductions.empty? ? [Float::NAN, Float::NAN] : reductions.minmax
  [size, inlined, out_of_line, reduction, low, high]
end

Dir.chdir(output) do
  File.open("timings.tsv", "w") do |file|
    file.puts "# elements\tinline_ns\tnoinline_ns\tlatency_reduction_pct\tmin_reduction_pct\tmax_reduction_pct"
    rows.each { |row| file.puts row.join("\t") }
  end
  FileUtils.cp(File.join(__dir__, "plot.gp"), "plot.gp")
  abort "gnuplot failed" unless system(gnuplot, "plot.gp")
end
puts "Wrote #{File.join(output, "inline-speedup.png")}"
puts "Wrote #{File.join(output, "inline-speedup-shuffle.png")}"
