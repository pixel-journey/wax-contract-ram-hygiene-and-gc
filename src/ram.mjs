export function gcBatch(rows, nowSec, maxRows) {
  if (maxRows < 1 || maxRows > 50) throw new Error("maxRows must be 1..50");
  const sorted = [...rows].sort((a, b) => a.expiresSec - b.expiresSec);
  const expired = sorted.filter(r => r.expiresSec <= nowSec).slice(0, maxRows);
  if (!expired.length) throw new Error("no expired rows");
  const drop = new Set(expired.map(r => r.id));
  return {
    erased: expired.length,
    remaining: rows.filter(r => !drop.has(r.id)),
  };
}
