import { readFileSync } from "node:fs";
import { Accounts, openDatabase } from "./accounts.ts";

const path = process.env.DQIX_DB;
if (!path) throw new Error("Set DQIX_DB to the preview database");
const db = openDatabase(path);
const save = process.argv[2];
const { code } = new Accounts(db).provision(save ? readFileSync(save) : undefined);
console.log(code);
db.close();
