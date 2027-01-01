import { createHash } from "node:crypto";
import { readdirSync, readFileSync, statSync } from "node:fs";
import { join } from "node:path";

export const storyFile = "ground-5/story.json";

const pins = {
  "opening-seven-route-1": "ed1558995e9ad7352047b35e79aaa96d8dc8d57efebd21e6e4c49c44204ed13f",
  "opening-cross-route-1": "55cdc1c01886c4b9eea349fe2545e5788cdc0cdea600f206b37b5f15eac5493a",
  "opening-sixth-route-1": "cfb57927d94dca34612ccde0db74b7cff57302cc83f4224abba89601f37b0518",
  "opening-two-route-1": "c341f48e52ec1542261747d042a66ae0f8a2d041cc5117b0f23a9cd89e754de6",
  "opening-from-1061-v1": "efd4726e5a5a999b4b7733d28644e8cbb3f4786c3f4adba7df47ebe9a58ed221",
  "opening-four-route-1": "93388e05f53bb829b5a4a93fb72a20a237177907e623b145970d4ba8375adc7a",
  "opening-three-route-1": "c539055b1af978395a36453bac752cd3dddeb01d9643e3428b20f8c926dca345",
  "opening-victory-route-1": "45db81a8b5386b4df3e996690af2b36d12259590c9ef1c24fd43e590210ea5dc",
  "opening-return-route-1": "9a30e58cddf7af773f1f6afb34a70b98777e8a893754973b47ceac2ef4419aa0",
  "opening-from-1011-route-1": "1ec1944a226c5b28e92236e67c5934f8915f9494bd71a9a8fd95fdf33030c8ad",
  "opening-from-1011-v1": "76a408a896a016a89291e2fab4159265a94c8c287107049224997896c4be30da",
  "opening-landing-route-1": "81bbb2382c9cd477970245ac38379f9bbe7f49a4c7b3d4d8c4b6d2449884c117",
  "opening-cave-route-1": "615d350621bba328d3f97863ccf5dd51e1f3fb9f3405213fbdbcad4d388024a7",
  "opening-quest25-route-1": "0a93670c5216f4832b8cb9f72457a601390894b7cbd95a8f4d15fb07a4697fe2",
  "opening-quest27-route-1": "57c2d55eaaeb5d8fead34ec7b6e98dccb27a9ef7fd6b3502304381ec01508730",
  "opening-vocations-route-1": "4ef2cae0b7060a00f40e72ea7f0a7f3be88bfa7683804f66a8e4e9902d755564",
  "opening-from-912-route-1": "3d05b9c436666197f13ea3abc9e63f08fa83c148c107a5e9a0942a80c64be2a2",
  "opening-from-912-v1": "e851b8d3e7b3f8854ddc2185ff7374da96abc3200a3b6e83169270d0fadce8c2",
  "opening-chapter-9-route-1": "b198c993faa8c41188a4819969a1fa3277ce92e435c82941a6c4320220ace43f",
  "opening-chapter-9-v1": "5a4a41449f7b6fe83415eb340580ec97a3edd542803d0e8129a1f721f1b465c8",
  "opening-after-8-route-1": "fb6d88bebcb5b1febd0ac2fd2a4612cdb15992432fbb22d4da109d8394236fee",
  "opening-after-8-v1": "0fd4a905d90e2af636ae9de39ec2cd34fa1640e6a38bcd78a0ea297d60760c94",
  "opening-chapter-8-route-1": "1a5dbb8f524a6a0dbb4884e32607b75bd75b28a78a10c94069c2d8870c3c73b2",
  "opening-chapter-8-v1": "b6a1f12720157d62d342d011a48feb7e08fe7e7de02fa65f1be2ca069ff92117",
  "opening-chapter-7-route-1": "79970923a17b1f17d57b4501ede99141bbb61446ffdb81e0a5f0d953b307e894",
  "opening-chapter-7-v1": "14eeabe1d9fc9ff99789ac4dc6d9b6d93bc2fc44ec41ae7c5de5499288510110",
  "opening-chapter-6-route-2": "dd5c0866810dd817d2426179421a97564350f2d09137a726f8ff240c44269c39",
  "opening-chapter-6-v1": "0a6b0503eee6a45b177f1cf836649b7748db4e64cc4e6e0cee54c35f810b474d",
  "opening-chapter-5-route-1": "41335279b7db1064ce2a734143ecd02d2d0dbb078a38da31f1b03f30190c190e",
  "opening-chapter-5-v1": "ad3e7aa8407c4181635cae5329254d02bd051a4b1d8dd5214f1f63b327179bfa",
  "opening-chapter-4-route-2": "7ced401eb322413e5b91284405f06a75c9df6c11877b6d9c15bcb1c1a487c369",
  "opening-chapter-4-v1": "2ae32d1180f0bd54cf9f633bf6c9111665f18068d852b398c259d7fbf4f0d83a",
  "opening-chapter-3-route-1": "c73b7a899bdf02374530ca78b938f1ac2898cdbdccccc28b157e17eb73038d43",
  "opening-chapter-3-v1": "1b2495a44a5df057f260bcebcc4b51f53e77e50cadf4db9cc2147efa29701070",
  "opening-chapter-2-v2": "0184f06d2d087d3718cde029cb2a93eba9f3d4bed6dd056971d38d8bb182fec4",
  "opening-chapter-1-route-2": "7796d7267090f4ed0dc8f6b14981243689d7b447e2cef2cc88b66c94cd7404b6",
  "opening-chapter-1": "bea3b7cb1ccf345c8e3c78514e5dab1ef1348fb3aaab2c913b315d9b33b16ba7",
  "opening-route-4": "bf691b33f13548a0847e3b03b250b6b54082950056cabd32727f74155e1f4f5a",
  "quest-starts-1": "dfba8ab12e58b806e00dfb292dba1c9a7937650c45d1025eaf02d9495fd825ec",
  "battle-order-1": "df57cdfb02db7adcf8a145ab73f8c6e1fc4e24ad0a642b812f26800f7dde276a",
  "quest-hunt-continuous-1": "72c96ee0db3007570edef7b263fc43d43b0da863ffb948746a820484ed6efa4a",
  "quest-hunt-repeat-1": "2d313e36e74f42150fd065617310f28ada8884a9237ea4324aa2bca5ca950f0a",
  "quest-hunt-6": "1472e7907467917b6d294e6890a5b55f275e8c2c54ea3a995994495123fff63b",
  "quest-hunt-walk-2": "2ea87f993a20dd318211c4994f686ae1de0c99049af5a92fd9dfa19540b925fc",
  "quest-hunt-5": "0c95d3a72138d1ee63a0be823bb732a6927b06339b28248d45687cc0803c7098",
  "quest-hunt-4": "cbad577da8ee5b86fade9b6e8152768e21b5e77772d05b8e884c8f0cd4ed1d72",
  "quest-hunt-3": "cf0f88be1bd4dd6b68066b6c78a6528ed81e7b33e4cd0ed43dda6d17909e9c1a",
  "quest-hunt-2": "a616482b5b84422fd9d8e0a0cc5d75263bec40e4ffa9f82c7a5f72e2047b8954",
  "quest-hunt-1": "29fd0b12b4ddea985d3f6df42a676c5d001b584bcf1f0badad674b1e5372b838",
  "quest-walk-1": "2e96d17ec6bf3b2b755fe7f02b885b2711d210356f2d16d1d48d0c33418293c7",
  "quest-shop-1": "700975093d37880e3864d521f87f78d29b71c715b28cf57f1eec9e308988c00b",
  "quest-pair-1": "8688db70252bb80eeac8fe0f4a98bd2d9adb286b46c14585bb67fa32942509a5",
  "quest-defeat-2": "fff444bb01a8c2743c8e0bebcdbf9f91f6ce941f0a1719c7397ca4d5422fe871",
  "quest-defeat-1": "376699f3d7e5c3e50f65bfbf652108f159991a969e56263cf275435ac025fb9c",
  "quest-gesture-room-1": "dad5f3f9360c27c199bd07a8a7eb7ef4caaa0662093b2656d6516a4102f9378b",
  "quest-equipment-2": "1ad5566e22039c9187563b2b3f81a550eb294278cbd7fc1a1b2fa69ff99107fc",
  "quest-travel-1": "275d155be0270df4cb20a3d0ee07c766d08d5d958fda19f1f099e3fb21648b68",
  "quest-gesture-1": "6806e0a8f163359b47d7334ab9a4ed61d562a998dd674b360f06eb303ed7cfe8",
  "quest-wallet-1": "76037059d39b13abaeed4123e79895db003449a0bdd55def8f06eab5de60b2b2",
  "quest-exchange-1": "5abfc382004827c17c7d847ad4e447e37cb3f83cc2496be352df19f9d33ffc20",
  "quest-equipment-1": "2912e37d16c8a807d91fdfd4f352c0fcd34261c6d9cd9c1155229e9ca072e4bb",
  "quest-scene-2": "276b06cd4f5ea7e18d4d93cc0099e91d4cbfdb17367eb60901653cd80213783c",
  "quest-scene-1": "6d7eb60db3efb5cad80d0991b338cfe62b966d7b70be465d4b377d87b05d8104",
  "quest-map-reward-1": "bf7ed0268c90882ca776ee26e7f894b39565038ec0c9f26f1f51b183e0cee7cf",
  "quest-delivery-2": "6a9cac36a3ad6ddd67907033b6a493df8b1c5ce0d78cd626fd83bcd88c2d0bba",
  "quest-delivery-1": "db4d6a0e909bd93289d95d01e6bfc25dd5658ddaeabd22a67ad4d5678f29b3fb",
  "quest-grotto-2": "30ec18d69154da76855dd25bf922e0995ef5ce4a398ba09241ac282a9b90dc48",
  "quest-battle-1": "6d927ec9fff09e494d1eee26e72f71132bbfb1729e74105a39715e9b04d95941",
  "quest-filters-1": "5026488f7f19d338181746ba343749d5bfd9b69aff4130c0343bf909149d38a8",
  "joined-return-1": "73831fe845bc544aa8335b7815858fa53c908e9a80ee76ac48c0a3fcdbaf92f4",
  "battle-rewards-1": "e6e659e99cd4b246e6964496d19cafde64487e7c86e92f214d00346ca4f551e5",
  "battle-coins-2": "2b870e541cda2f0796dc121884104c428e29f69b7b680520e2a22c6b40ab9420",
  "battle-spells-1": "ca1c3918aeae6ca4f361a137a81f18ca57b038e50b08561d2d3af1b0e272a566",
  "battle-menu-2": "9b79f309ac6acdd976303b4dbd3eac84be03a00d67d296236b158aa574d90dbc",
  "battle-items-1": "530d6d00f1be41939f27098709811c2bbc97f86b9f5fcdb20c3c966670a00acc",
  "battle-scenes-1": "5d1a5e0f5643382446b9284a7926d540fa9a01ad8dd3e7b43dafd561920a5eba",
  "battle-tactics-3": "906c0bcff253f2f0436bc8479c05c67588d49e3c4dbe73a1b55d3458d6480aaa",
  "battle-votes-1": "b1468842e5ca2cb4100c89a33944419e736524790f08700289d87fc98df1dc0a",
  "joined-random-3": "266f9d565ad12167c4289699a7e664913001284ed1866294d01505380058836c",
  "joined-turns-1": "7a051e4cdc26c1ed9c3dd4a78bffc9c21484df318a3d6d39dd574901c7440c9d",
  "joined-journeys-1": "20fd6ccfd2c674676dba12649c0c03399ec61b26220f899ab39dfbd2ead0c842",
  "joined-chapter-2": "02155a3e7678965fcd4234ac56653c9956b5ba8961089bda9de25ad0ef6a4511",
  "split-join-3": "391bdf918304826dc16998160f0335e41017a84e22f600e8e0af2cf5d95180b8",
  "split-random-4": "db5b84263c6e710452ee00d73b4ac69b708cfee81299e0c67aecd5b1a5e764c1",
  "split-gold-1": "35cd379aa039a39286195b3057af44262b0e638f036b33148ef4994a416df70f",
  "split-records-2": "9ee85309165dfd2af8e7c7530d24e44a90b32056c1479a89054ca63acafd8c04",
  "split-visits-1": "b285bfc6cae36348cae2e1e882e6d03b77773f83d6d4c5a3cd8aaff2894cb1e8",
  "joined-battles-3": "c9b8c532b4bd8dc7308085e5a25d8dcbef25c4147911f20a30a42e39a94a3ccc",
  "joined-counters-2": "b6d8461dfe6d6d11607948fac148564fb1fa7da4656510583b089ef4819e2291",
  "joined-boss-2": "a7ce7c112e2bfb71c4a5b2d7d790f7c36c04fdb8469072d1cd0c27013edf0f84",
  "joined-runs-1": "ab5a63b5a2035df9638f5cd65826da2aaa39a9208adc08e7ba35654d8fa28b2e",
  DQIX_ROM: "a5bbe96f69256d973c145d92e69bb8813b6f07edf28abfd9d69b9c2c75599b32",
  DQIX_BASE_SAVE: "cf0f43b43e52a3e03952424806c873a25681e85f42141ebc08556ab5781c24a8",
  DQIX_MOVIE_INPUT: "43ead6237af124655ba16bfc10a0bf19b3d35f735f6a58fb2e5e79a71bf8a4a7",
  DQIX_MOVIE_SCREENS: "58f796ee4913c2a93664dd81e6092848aefe8b6da5fc96299158b8f6d3f83959",
  "player-saves/quest5-before.sav": "78f92af78cd673aad65830d6b849b0e41b3ce0473d9867e30ffd3bf258a8becf",
  DQIX_PARTY_SAVES: "416bfa5e003e9c0ca67f6f82de703673bd412eef11e85d7b9240723f914fc9ad",
  DQIX_STORY_SAVES: "1bae620e8f9608e2773460195e3e682381c8dfe6c18a49c7b56ac24c87615f8b",
  DQIX_HARVEST_DIR: "6a42b4a379c2b39be6233387e702193c4cd9d06f529ec1568311c39c0f3df747",
  DQIX_CARTRIDGE: "6626e4cb415f68bf19f3e24c7d77d49bd9a2b5f1c3dd46660c4d8b635224036b",
  DQIX_QUESTS: "58834f4c6ccf5e174eb750d969be262db288f85f2545b107610b9a8a0a97f586",
  DQIX_ORIGINAL_RULES: "a510e499944a0b64a2be3bcf40e2edf65498def431e8bbfce9c114610042d1f0",
  DQIX_BATTLE_TRIAL: "3a4e86e2f09f2e5e316a974a583e1b3984317033254ea99049779cdb9832bc51",
  DQIX_STORY_TRIAL: "01886f0bf002b19f463dc28baf6e376559094d7740a55be53be37c1928235230",
  DQIX_JOINED_TRIAL: "6643da786fcc2505e72f2859646b8495fdbfdaef2445bd6605579651b96ed91c",
  DQIX_REVIEW_TRIAL: "fe5d2164949b80a0ebb6acb14c935aeeed77bc8ae6a3a8e2b4885558b73decbe",
  DQIX_GROTTO: "0ee1bf2d89d2f333befaefe3bd6453ab66620e29b6051c5d203ddb554e31e869",
  "second-movie/selected": "f4f8be1441bf771274304306b0a620eb3d9a318d69d7ce81b15c8c6b6caf3de7",
  [storyFile]: "c24b079fbadb0d9c4e41c5a02c633f57067ab0cbb7e1f522d8a1c7f8a8a11591",
};

function sha256(file: string) {
  return createHash("sha256").update(readFileSync(file)).digest("hex");
}

// Hash relative names and fixed-length file digests, independent of checkout and directory order.
function digest(path: string) {
  if (statSync(path).isFile()) return sha256(path);
  const hash = createHash("sha256");
  for (const name of readdirSync(path, { recursive: true, encoding: "utf8" }).sort()) {
    const file = join(path, name);
    if (statSync(file).isFile()) hash.update(name).update("\0").update(sha256(file));
  }
  return hash.digest("hex");
}

export function checkInputs(env = process.env) {
  const paths: Record<string, string | undefined> = {
    ...env,
    "opening-seven-route-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-seven-route-1"),
    "opening-cross-route-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-cross-route-1"),
    "opening-sixth-route-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-sixth-route-1"),
    "opening-two-route-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-two-route-1"),
    "opening-from-1061-v1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-from-1061-v1"),
    "opening-chapter-3-route-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-3-route-1"),
    "opening-four-route-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-four-route-1"),
    "opening-three-route-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-three-route-1"),
    "opening-victory-route-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-victory-route-1"),
    "opening-return-route-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-return-route-1"),
    "opening-from-1011-route-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-from-1011-route-1"),
    "opening-from-1011-v1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-from-1011-v1"),
    "opening-landing-route-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-landing-route-1"),
    "opening-cave-route-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-cave-route-1"),
    "opening-quest25-route-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-quest25-route-1"),
    "opening-quest27-route-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-quest27-route-1"),
    "opening-vocations-route-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-vocations-route-1"),
    "opening-from-912-route-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-from-912-route-1"),
    "opening-from-912-v1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-from-912-v1"),
    "opening-chapter-9-route-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-9-route-1"),
    "opening-chapter-9-v1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-9-v1"),
    "opening-after-8-route-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-after-8-route-1"),
    "opening-after-8-v1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-after-8-v1"),
    "opening-chapter-8-route-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-8-route-1"),
    "opening-chapter-8-v1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-8-v1"),
    "opening-chapter-7-route-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-7-route-1"),
    "opening-chapter-7-v1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-7-v1"),
    "opening-chapter-6-route-2":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-6-route-2"),
    "opening-chapter-6-v1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-6-v1"),
    "opening-chapter-5-route-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-5-route-1"),
    "opening-chapter-5-v1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-5-v1"),
    "opening-chapter-4-route-2":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-4-route-2"),
    "opening-chapter-4-v1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-4-v1"),
    "opening-chapter-3-v1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-3-v1"),
    "opening-chapter-2-v2": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-2-v2"),
    "player-saves/quest5-before.sav":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../player-saves/quest5-before.sav"),
    "opening-chapter-1-route-2":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-1-route-2"),
    "opening-chapter-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-chapter-1"),
    "opening-route-4": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../opening-route-4"),
    "quest-starts-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-starts-1"),
    "battle-order-1": env.DQIX_ORIGINAL_RULES && join(env.DQIX_ORIGINAL_RULES, "../battle-order-1"),
    "quest-hunt-continuous-1":
      env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-hunt-continuous-1"),
    "quest-hunt-repeat-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-hunt-repeat-1"),
    "quest-hunt-6": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-hunt-6"),
    "quest-hunt-walk-2": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-hunt-walk-2"),
    "quest-hunt-5": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-hunt-5"),
    "quest-hunt-4": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-hunt-4"),
    "quest-hunt-3": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-hunt-3"),
    "quest-hunt-2": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-hunt-2"),
    "quest-hunt-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-hunt-1"),
    "quest-walk-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-walk-1"),
    "quest-shop-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-shop-1"),
    "quest-pair-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-pair-1"),
    "quest-defeat-2": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-defeat-2"),
    "quest-defeat-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-defeat-1"),
    "quest-gesture-room-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-gesture-room-1"),
    "quest-equipment-2": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-equipment-2"),
    "quest-travel-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-travel-1"),
    "quest-gesture-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-gesture-1"),
    "quest-wallet-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-wallet-1"),
    "quest-exchange-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-exchange-1"),
    "quest-equipment-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-equipment-1"),
    "quest-scene-2": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-scene-2"),
    "quest-scene-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-scene-1"),
    "quest-map-reward-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-map-reward-1"),
    "quest-delivery-2": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-delivery-2"),
    "quest-delivery-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-delivery-1"),
    "quest-grotto-2": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-grotto-2"),
    "quest-battle-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-battle-1"),
    "quest-filters-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../quest-filters-1"),
    "joined-return-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../joined-return-1"),
    "battle-rewards-1": env.DQIX_BATTLE_TRIAL && join(env.DQIX_BATTLE_TRIAL, "../battle-rewards-1"),
    "battle-coins-2": env.DQIX_BATTLE_TRIAL && join(env.DQIX_BATTLE_TRIAL, "../battle-coins-2"),
    "battle-spells-1": env.DQIX_BATTLE_TRIAL && join(env.DQIX_BATTLE_TRIAL, "../battle-spells-1"),
    "battle-menu-2": env.DQIX_BATTLE_TRIAL && join(env.DQIX_BATTLE_TRIAL, "../battle-menu-2"),
    "battle-items-1": env.DQIX_BATTLE_TRIAL && join(env.DQIX_BATTLE_TRIAL, "../battle-items-1"),
    "battle-scenes-1": env.DQIX_BATTLE_TRIAL && join(env.DQIX_BATTLE_TRIAL, "../battle-scenes-1"),
    "battle-tactics-3": env.DQIX_BATTLE_TRIAL && join(env.DQIX_BATTLE_TRIAL, "../battle-tactics-3"),
    "battle-votes-1": env.DQIX_BATTLE_TRIAL && join(env.DQIX_BATTLE_TRIAL, "../battle-votes-1"),
    "joined-random-3": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../joined-random-3"),
    "joined-turns-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../joined-turns-1"),
    "joined-journeys-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../joined-journeys-1"),
    "joined-chapter-2": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../joined-chapter-2"),
    "split-join-3": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../split-join-3"),
    "split-random-4": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../split-random-4"),
    "split-gold-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../split-gold-1"),
    "split-records-2": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../split-records-2"),
    "split-visits-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../split-visits-1"),
    "joined-battles-3": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../joined-battles-3"),
    "joined-counters-2": env.DQIX_GROTTO && join(env.DQIX_GROTTO, "../joined-counters-2"),
    "joined-boss-2": env.DQIX_GROTTO && join(env.DQIX_GROTTO, "../joined-boss-2"),
    "joined-runs-1": env.DQIX_JOINED_TRIAL && join(env.DQIX_JOINED_TRIAL, "../joined-runs-1"),
    "second-movie/selected": env.DQIX_CARTRIDGE && join(env.DQIX_CARTRIDGE, "../second-movie/selected"),
    [storyFile]: env.DQIX_STORY_SAVES && join(env.DQIX_STORY_SAVES, "..", storyFile),
  };
  const errors: string[] = [];
  for (const [name, expected] of Object.entries(pins)) {
    const path = paths[name];
    try {
      if (!path) throw Error();
      const actual = digest(path);
      if (actual !== expected) errors.push(`Changed ${name}: ${actual}`);
    } catch {
      errors.push(`Missing or unreadable ${name}`);
    }
  }
  const game = env.DQIX_BUILD ?? join(import.meta.dir, "../../game/build");
  const rules = join(import.meta.dir, "../../world/build");
  const wasm = join(game, "game.wasm");
  const metadata = join(game, "game.json");
  for (const file of [wasm, metadata, join(rules, "rules.wasm"), join(rules, "rules.json")]) {
    try {
      const bytes = readFileSync(file);
      if (!bytes.length) throw Error();
      if (file === wasm) {
        // The metadata can be left over from a different build. Check a debug-only export too.
        const exports = WebAssembly.Module.exports(new WebAssembly.Module(bytes));
        if (!exports.some(({ name }) => name === "func_020d05ec"))
          errors.push(`Missing debug exports in ${file}`);
      }
      if (file === metadata && !JSON.parse(bytes.toString()).functions?.length)
        errors.push(`Missing debug function names in ${file}`);
    } catch {
      errors.push(`Missing or invalid ${file}`);
    }
  }
  if (errors.length) {
    console.error(errors.join("\n"));
    process.exit(1);
  }
}

if (import.meta.main) checkInputs();
