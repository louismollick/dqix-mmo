import { describe, expect, it } from "vitest";
import { compileJob, objectsRecipe, parseCc1, type RecompArgs, recipeOf, recompRuns } from "./objects-recipe";

// A returning player's kept objects are linked again when objectsRecipe() (with the bundle's
// objects-version) is the same as theirs: a command that changes while the recipe doesn't
// relinks objects a full build wouldn't make, and the game falls out of step with the server.

const CC1 = "-cc1 -triple wasm32-unknown-emscripten -O1 -emit-obj -ffp-contract=off -I /sysroot/runtime";
const cc1 = new TextEncoder().encode(`${CC1}\n`);
const args: RecompArgs = {
  arm9: ["--config", "config/usa/arm9", "--hle", "hle.txt"],
  arm7: ["--hle", "hle7.txt"],
};
const none = new Uint8Array();
const recipe = objectsRecipe(cc1, args);
const job = compileJob(parseCc1(cc1), "f.c", none, { "f.h": none });

describe("objectsRecipe", () => {
  it("is the same for the same commands", () => {
    expect(objectsRecipe(new TextEncoder().encode(CC1), structuredClone(args))).toBe(recipe);
  });

  it("covers every file: their commands differ only in the file's path", () => {
    // (it reads one sample file's job; a flag for some files only would need them all in it)
    const other = compileJob(parseCc1(cc1), "sub/main_00.c", new Uint8Array([1, 2]), {
      "a.h": none,
      "sub/b.h": none,
    });
    expect(JSON.stringify(other.runs).replaceAll("/gen/sub/main_00.c", "/gen/f.c")).toBe(
      JSON.stringify(job.runs),
    );
    expect(other.output).toBe(job.output);
  });

  it("changes with each argument of cc1.txt", () => {
    const words = CC1.split(" ");
    for (let i = 0; i < words.length; i++) {
      const without = words.filter((_, j) => j !== i).join(" ");
      expect(objectsRecipe(new TextEncoder().encode(without), args), `without ${words[i]}`).not.toBe(recipe);
    }
  });

  it("changes when any argument of either clang run changes, or a run is added or dropped", () => {
    const recomp = recompRuns(args);
    const base = recipeOf(recomp, job);
    expect(base).toBe(recipe);
    const variants = job.runs.flatMap((run, r) => [
      ...run.map((_, a) => job.runs.map((x, k) => (k === r ? x.map((w, b) => (b === a ? `${w}x` : w)) : x))),
      job.runs.map((x, k) => (k === r ? [...x, "-g"] : x)),
      job.runs.filter((_, k) => k !== r),
    ]);
    variants.push([...job.runs, ["-cc1"]]);
    for (const runs of variants)
      expect(recipeOf(recomp, { ...job, runs }), JSON.stringify(runs)).not.toBe(base);
    expect(recipeOf(recomp, { ...job, output: "/out/y.o" })).not.toBe(base);
    expect(recipeOf(recomp, { ...job, files: { ...job.files, "/gen/g.h": none } })).not.toBe(base);
  });

  it("changes with the recompiler's commands", () => {
    expect(objectsRecipe(cc1, { ...args, arm9: [...args.arm9, "--x"] })).not.toBe(recipe);
    expect(objectsRecipe(cc1, { ...args, arm7: [] })).not.toBe(recipe);
    const recomp = recompRuns(args);
    recomp.forEach((run, r) => {
      run.argv.forEach((_, a) => {
        const changed = recomp.map((x, k) =>
          k === r ? { ...x, argv: x.argv.map((w, b) => (b === a ? `${w}x` : w)) } : x,
        );
        expect(recipeOf(changed, job)).not.toBe(recipe);
      });
    });
  });

  it("compiles to bitcode at -O1, then generates code at -O0", () => {
    expect(job.runs[0]).toContain("-emit-llvm-bc");
    expect(job.runs[0]).toContain("-O1");
    expect(job.runs[1]).toContain("-emit-obj");
    expect(job.runs[1]).toContain("-O0");
    expect(job.files).toHaveProperty(["/gen/f.h"]);
  });
});
