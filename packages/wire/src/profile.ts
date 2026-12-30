export type Birthday = { year: number; month: number; day: number; shown: boolean };
export type Profile = {
  location: number;
  birthday: Birthday;
  title: number;
  style: number;
  greeting: number[];
};
export type ProfileOffer = { current: Profile; vocation: number; female: boolean; titles: number[] };

function inRange(n: unknown, min: number, max: number) {
  return typeof n === "number" && Number.isInteger(n) && n >= min && n <= max;
}
export function days(year: number, month: number) {
  return month === 2 ? (year % 4 === 0 ? 29 : 28) : [4, 6, 9, 11].includes(month) ? 30 : 31;
}
export function validEdit(value: unknown): value is Partial<Profile> {
  if (!value || typeof value !== "object" || Array.isArray(value)) return false;
  return Object.entries(value).every(([key, v]) => {
    switch (key) {
      case "title":
        return inRange(v, 0, 2047);
      case "style":
        return inRange(v, 0, 15);
      case "location":
        return inRange(v, 0, 1023);
      case "greeting":
        return Array.isArray(v) && v.length <= 57 && v.every((n) => inRange(n, 1, 255));
      case "birthday":
        return (
          !!v &&
          typeof v === "object" &&
          Object.keys(v).length === 4 &&
          inRange(v.year, 1, 4095) &&
          inRange(v.month, 1, 12) &&
          inRange(v.day, 1, days(v.year, v.month)) &&
          typeof v.shown === "boolean"
        );
      default:
        return false;
    }
  });
}
export function validProfile(offer: ProfileOffer) {
  return (
    !!offer &&
    typeof offer.female === "boolean" &&
    inRange(offer.vocation, 700, 763) &&
    Array.isArray(offer.titles) &&
    offer.titles.length <= 480 &&
    offer.titles.every((x) => inRange(x, 1, 479)) &&
    validEdit(offer.current) &&
    Object.keys(offer.current).length === 5
  );
}
