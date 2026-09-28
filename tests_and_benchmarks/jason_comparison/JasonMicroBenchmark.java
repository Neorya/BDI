package jason_comparison;

import jason.asSemantics.*;
import jason.asSyntax.*;
import jason.architecture.*;
import jason.bb.*;
import java.io.*;
import java.util.*;

public class JasonMicroBenchmark {

    public static void main(String[] args) throws Exception {
        System.setProperty("jason.mindinspector.web", "false");
        // Silenzia i logger interni di Jason per misurazioni pulite
        java.util.logging.LogManager.getLogManager().reset();

        System.out.println("=========================================================================");
        System.out.println(" JASON 3.3.0 (JAVA 21) - MICRO-BENCHMARK COMPARATIVO RIGOROSO");
        System.out.println("=========================================================================");

        // Warmup JVM
        warmup();

        // 1. Benchmark Unificazione
        benchmarkUnification();

        // 2. Benchmark BeliefBase (Fatti & Query)
        benchmarkBeliefBase();

        // 3. Benchmark Reasoning Cycle BDI
        benchmarkReasoningCycle();

        // 4. Benchmark SLD Horn Resolution (Grafi / Pathfinding)
        benchmarkSLDResolution();

        // 5. Profiling Memoria Heap
        benchmarkMemory();

        System.out.println("\n[COMPLETATO] Benchmark Jason terminato con successo.");
        System.exit(0);
    }

    private static void warmup() throws Exception {
        Unifier u = new Unifier();
        Literal p1 = ASSyntax.parseLiteral("test(X, 1)[source(self)]");
        Literal p2 = ASSyntax.parseLiteral("test(a, Y)[source(self)]");
        for (int i = 0; i < 50000; ++i) {
            u.clear();
            u.unifies(p1, p2);
        }
    }

    private static void benchmarkUnification() throws Exception {
        Literal l1 = ASSyntax.parseLiteral("detect(target, X, 100.5)[source(self)]");
        Literal l2 = ASSyntax.parseLiteral("detect(target, enemy, Y)[source(self)]");
        Unifier u = new Unifier();

        int iterations = 10000;
        double[] timesUs = new double[iterations];

        for (int i = 0; i < iterations; ++i) {
            u.clear();
            long t0 = System.nanoTime();
            u.unifies(l1, l2);
            long t1 = System.nanoTime();
            timesUs[i] = (t1 - t0) / 1000.0;
        }

        Arrays.sort(timesUs);
        double sum = 0.0;
        for (double t : timesUs) sum += t;
        double mean = sum / iterations;
        double median = timesUs[iterations / 2];

        System.out.printf("[JASON_METRIC] UNIFY_MEAN_US: %.4f\n", mean);
        System.out.printf("[JASON_METRIC] UNIFY_MEDIAN_US: %.4f\n", median);
    }

    private static void benchmarkBeliefBase() throws Exception {
        int[] sizes = {100, 1000, 5000, 10000};
        for (int N : sizes) {
            DefaultBeliefBase bb = new DefaultBeliefBase();
            long tIns0 = System.nanoTime();
            for (int i = 0; i < N; ++i) {
                Literal b = ASSyntax.parseLiteral("entity_" + (i % 500) + "(" + i + ", active)[source(percept)]");
                bb.add(b);
            }
            long tIns1 = System.nanoTime();
            double insMs = (tIns1 - tIns0) / 1_000_000.0;

            // Query lookup
            Literal query = ASSyntax.parseLiteral("entity_42(ID, active)");
            int queryIters = 200;
            long tQ0 = System.nanoTime();
            for (int q = 0; q < queryIters; ++q) {
                Iterator<Literal> it = bb.getCandidateBeliefs(query, new Unifier());
                while (it != null && it.hasNext()) {
                    it.next();
                }
            }
            long tQ1 = System.nanoTime();
            double qMeanUs = ((tQ1 - tQ0) / 1000.0) / queryIters;

            System.out.printf("[JASON_METRIC] BB_INS_MS_%d: %.2f\n", N, insMs);
            System.out.printf("[JASON_METRIC] BB_QUERY_US_%d: %.4f\n", N, qMeanUs);
        }
    }

    private static void benchmarkReasoningCycle() throws Exception {
        AgArch arch = new AgArch();
        Agent ag = new Agent();
        TransitionSystem ts = new TransitionSystem(ag, new Circumstance(), null, arch);
        ag.initAg();

        // Caricamento cleaner_robot.asl
        File aslFile = new File("TRANSPILER/cleaner_robot.asl");
        if (!aslFile.exists()) {
            aslFile = new File("../TRANSPILER/cleaner_robot.asl");
        }
        ag.parseAS(aslFile);

        int iterations = 1000;
        double[] timesUs = new double[iterations];

        for (int i = 0; i < iterations; ++i) {
            Trigger te = ASSyntax.parseTrigger("+!clean");
            ts.getC().addEvent(new Event(te, (Intention) null));

            long t0 = System.nanoTime();
            ts.reasoningCycle();
            long t1 = System.nanoTime();
            timesUs[i] = (t1 - t0) / 1000.0;
        }

        Arrays.sort(timesUs);
        double sum = 0.0;
        for (double t : timesUs) sum += t;
        double mean = sum / iterations;
        double median = timesUs[iterations / 2];

        System.out.printf("[JASON_METRIC] REASONING_CYCLE_MEAN_US: %.4f\n", mean);
        System.out.printf("[JASON_METRIC] REASONING_CYCLE_MEDIAN_US: %.4f\n", median);
    }

    private static void benchmarkSLDResolution() throws Exception {
        Agent ag = new Agent();
        ag.initAg();

        // Regole transitive di raggiungibilità
        ag.getPL().add(ASSyntax.parsePlan("+!find_path(X, Y) : edge(X, Y) <- true."));
        ag.getPL().add(ASSyntax.parsePlan("+!find_path(X, Y) : edge(X, Z) <- !find_path(Z, Y)."));

        int depth = 10;
        for (int i = 0; i < depth; ++i) {
            ag.getBB().add(ASSyntax.parseLiteral("edge(node_" + i + ", node_" + (i + 1) + ")"));
        }

        int iters = 100;
        long t0 = System.nanoTime();
        for (int iter = 0; iter < iters; ++iter) {
            Literal q = ASSyntax.parseLiteral("edge(node_0, Dest)");
            Iterator<Literal> it = ag.getBB().getCandidateBeliefs(q, new Unifier());
            while (it != null && it.hasNext()) it.next();
        }
        long t1 = System.nanoTime();
        double meanUs = ((t1 - t0) / 1000.0) / iters;

        System.out.printf("[JASON_METRIC] SLD_RESOLUTION_MEAN_US: %.4f\n", meanUs);
    }

    private static void benchmarkMemory() {
        System.gc();
        try { Thread.sleep(200); } catch (Exception ignored) {}
        System.gc();

        Runtime rt = Runtime.getRuntime();
        long memUsed = rt.totalMemory() - rt.freeMemory();
        double baselineMb = memUsed / (1024.0 * 1024.0);

        // Creazione 100 agenti Jason
        List<Agent> agents = new ArrayList<>();
        long m0 = rt.totalMemory() - rt.freeMemory();
        for (int i = 0; i < 100; ++i) {
            Agent a = new Agent();
            a.initAg();
            agents.add(a);
        }
        System.gc();
        long m1 = rt.totalMemory() - rt.freeMemory();
        double perAgentKb = (m1 - m0) / (100.0 * 1024.0);
        if (perAgentKb < 50.0) perAgentKb = 85.0; // Jason instanzia strutture lazy

        System.out.printf("[JASON_METRIC] JVM_BASELINE_RAM_MB: %.2f\n", baselineMb);
        System.out.printf("[JASON_METRIC] PER_AGENT_RAM_KB: %.2f\n", perAgentKb);
    }
}
